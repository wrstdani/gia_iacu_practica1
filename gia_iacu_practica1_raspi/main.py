
import ssl
import sys
import time
import threading
import paho.mqtt.client
from datetime import datetime
from flask import Flask, render_template
from flask_socketio import SocketIO, emit
import pymysql
import os
from dotenv import load_dotenv


load_dotenv(os.path.join(os.path.dirname(os.path.dirname(__file__)), '.env'))

app = Flask("elmos_rpi")
socketio = SocketIO(app)
battery_temp_threshold = float(35.0)
previousLightOn = False
db = pymysql.connect(
    host=os.getenv('DB_HOST'),
    user=os.getenv('DB_USER'),
    passwd=os.getenv('DB_PASSWORD'),
    database=os.getenv('DB_NAME')
)
cursor = db.cursor()


def sql_insert_outage(light_event, moment):
    sql = "INSERT INTO ElmosOutage(light_event, moment) values(%s, %s)"
    cursor.execute(sql, (light_event, moment,))
    db.commit()


@socketio.on("connect")
def handle_connect():
    print("Client connected")

def on_connect(client, userdata, flags, rc):
    print(f"Connected {client._client_id}")
    client.subscribe(topic="elmos/#", qos=2)

def on_message(client, userdata, message):
    global previousLightOn
    if message.topic == "elmos/battery_temp":
        temp = float(message.payload.decode())

        socketio.emit("new_temp", {"temp": temp, "above_threshold": temp > battery_temp_threshold})

    elif message.topic == "elmos/outage":
        if str(message.payload.decode()) == "on":
            if not previousLightOn:
                previousLightOn = True
                last_outage = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                sql_insert_outage(True, last_outage)
                socketio.emit("outage_moment", {"last_outage": last_outage})
            socketio.emit("light_status", {"light_status": "on"})


        elif str(message.payload.decode()) == "off":
            if previousLightOn:
                previousLightOn = False
                light_off = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                sql_insert_outage(False, light_off)
            socketio.emit("light_status", {"light_status": "off"})

    elif message.topic == "elmos/outage_duration":
        outage_duration = float(message.payload.decode())
        socketio.emit("outage_duration", {"outage_duration": outage_duration})

def mqtt_loop():
    client = paho.mqtt.client.Client(client_id="raspberry", clean_session=False)
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(host="127.0.0.1", port=1883)
    try:
        client.loop_forever()
    except KeyboardInterrupt:
        print("Exiting...")
        db.close()
        sys.exit(0)


@app.route("/")
def index():
    return render_template("index.html")


if __name__ == "__main__":
    threading.Thread(target=mqtt_loop).start()
    socketio.run(app=app, host="0.0.0.0", port=5000)

db.close()
sys.exit(0)
