# Práctica 1 - Inteligencia Ambiental y Computación Ubicua
> Este repositorio contiene el código fuente que se ejecuta en los dos dispositivos principales del sistema (Raspberry Pi y ESP32) así como varios PDFs relativos a la práctica 1 de la asignatura Inteligencia Ambiental y Computación Ubicua (curso 2024-2025).

Estructura del proyecto
---
```bash
├── gia_iacu_practica1_esp32  # Código ESP32
│   ├── elmos_lightevent.h  # Gestión de encendidos/apagados de la luz
│   ├── elmos_mqtt.h  # MQTT
│   ├── elmos_temp.h  # Monitorización de la temperatura de la batería
│   ├── elmos_wifi.h  # Gestión de Wi-Fi
│   └── gia_iacu_practica1_esp32.ino  # Código principal
├── gia_iacu_practica1_raspi  # Código Raspberry Pi
│   ├── main.py  # Código principal
│   ├── requirements.txt  # Librerías de Python
│   ├── static  # Frontend web
│   │   └── styles.css
│   └── templates  # Frontend web
│       └── index.html
├── README.md
└── resources  # PDFs
    ├── Enunciado Práctica 1.pdf  # Enunciado de la práctica
    ├── gia_iacu_p1_manual.pdf  # Manual para replicar sistema
    └── gia_iacu_p1_memoria.pdf  # Memoria de la práctica
```

Más información
---
- En `resources/gia_iacu_p1_manual.pdf` podemos observar cómo replicar el comportamiento de este sistema.
- En `resources/gia_iacu_p1_memoria.pdf` podemos encontrar un planteamiento más profundo del sistema junto con esquemas e ilustraciones relativas al funcionamiento del mismo.
