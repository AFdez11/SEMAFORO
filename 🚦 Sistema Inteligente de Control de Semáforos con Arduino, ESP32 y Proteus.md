# 🚦 Sistema Inteligente de Control de Semáforos con Arduino, ESP32 y Proteus

## Automatización y control de una intersección vial mediante semáforos vehiculares y peatonales

![Arduino](https://img.shields.io/badge/Arduino-Mega-blue)
![ESP32](https://img.shields.io/badge/ESP32-IoT-success)
![Proteus](https://img.shields.io/badge/Proteus-8.6-orange)
![Estado](https://img.shields.io/badge/Estado-Funcional-brightgreen)
![Proyecto](https://img.shields.io/badge/Proyecto-Académico-lightgrey)

---

## 📌 Descripción del proyecto

Este proyecto consiste en el diseño, simulación e implementación de un sistema de control de semaforización para una intersección de cuatro vías, desarrollado mediante **Arduino Mega**, **ESP32** y el software de simulación **Proteus 8.6**.

El sistema regula el flujo vehicular y peatonal mediante una secuencia de tiempos programada, permitiendo controlar la circulación en las vías principales y secundarias, así como los giros habilitados en cada sentido.

Además de la simulación electrónica, se desarrolló una maqueta física con una estructura modular de **60 × 60 cm**, diseñada para representar una intersección urbana con doble carril y cruces peatonales.

---

## 🎯 Objetivos

- Diseñar un sistema de control para una intersección semaforizada.
- Simular el circuito electrónico en Proteus.
- Programar el funcionamiento mediante Arduino.
- Integrar semáforos peatonales.
- Implementar el control de giros en diferentes direcciones.
- Construir una maqueta funcional.
- Representar un entorno urbano lo más realista posible.

---

## 🚦 Lógica de funcionamiento

La secuencia utilizada para controlar cada semáforo es la siguiente:

```text id="yjh3ps"
🔴 Rojo
🔴🟡 Rojo + amarillo
🟢 Verde
⏳ Tiempo de circulación
🟡 Amarillo
🔴 Rojo
```

Esta secuencia se ejecuta de manera cíclica para coordinar el tráfico en la intersección.

---

## 🛣️ Distribución de los semáforos

| Semáforo | Función |
| --- | --- |
| A | Vía secundaria |
| B | Vía secundaria |
| C | Vía principal |
| D | Vía principal |
| E | Giro este-sur |
| F | Giro oeste-norte |
| G | Giro norte-este |
| H | Giro sur-oeste |
| 🚶 | Cruces peatonales |

---

## 🚶 Control peatonal

El sistema permite el paso de los peatones únicamente cuando los semáforos de giro se encuentran habilitados.

### Giro este-sur y oeste-norte

```text id="xh5n4z"
Semáforos E y F habilitados
               ↓
Cruce peatonal habilitado
```

---

### Giro norte-este y sur-oeste

```text id="v0lgy3"
Semáforos G y H habilitados
               ↓
Cruce peatonal habilitado
```

---

## 🧰 Componentes utilizados

### Hardware

- Arduino Mega.
- ESP32.
- LED.
- Resistencias.
- Cables de conexión.
- Fuente de alimentación.
- Maqueta física.

### Software

- Proteus 8.6.
- Arduino IDE.
- Librerías de Arduino para Proteus.

---

## 🏗️ Diseño del circuito

El circuito fue desarrollado y probado mediante simulación en Proteus.

Las principales características del diseño son:

- Control independiente de cada semáforo.
- Sincronización mediante temporizadores.
- Integración de semáforos vehiculares.
- Integración de semáforos peatonales.
- Control de giros en cada sentido.

---

## 📂 Estructura del proyecto

```text id="ax2khv"
📁 Sistema-de-Semaforizacion

├── 📁 Código Arduino
│   └── Semaforo.ino
│
├── 📁 Simulación Proteus
│   └── Semaforo.pdsprj
│
├── 📁 Imágenes
│   ├── Circuito.png
│   ├── Simulación.png
│   └── Maqueta.jpg
│
└── README.md
```

---

## 📐 Diseño de la maqueta

| Característica | Dimensiones |
| --- | --- |
| Tablero principal | 60 × 60 cm |
| Bloques individuales | 20 × 20 cm |
| Distribución | 3 × 3 |
| Tipo de vía | Doble carril |

La construcción de la maqueta permitió representar una intersección urbana con zonas peatonales, carriles de circulación y áreas decorativas.

---

## 🔄 Etapas del desarrollo

- [x] Diseño del circuito.
- [x] Programación del Arduino.
- [x] Simulación en Proteus.
- [x] Integración de semáforos peatonales.
- [x] Construcción de la maqueta.
- [x] Implementación del sistema.

---

## 📸 Resultados

> Agrega aquí las capturas de pantalla de tu simulación y fotografías de la maqueta.

```text id="u8dgx4"
📷 Simulación en Proteus.

📷 Circuito electrónico.

📷 Código implementado.

📷 Maqueta terminada.
```

---

## 🎥 Presentación del proyecto

Durante la sustentación se abordaron los siguientes aspectos:

- Diseño del circuito.
- Componentes utilizados.
- Programación del sistema.
- Funcionamiento del semáforo.
- Demostración del prototipo.

---

## 🚀 Posibles mejoras

- Implementación de sensores de tráfico.
- Control automático según la cantidad de vehículos.
- Integración con Internet mediante ESP32.
- Monitoreo remoto.
- Sistema inteligente de optimización del tráfico.

---

## 👨‍💻 Proyecto académico

Desarrollado como parte de la asignatura de **Electrónica Digital** en el programa de **Ingeniería de Sistemas**.

---

## ⭐ ¡Gracias por visitar este repositorio!

Si el proyecto te gustó, no olvides dejar una estrella.

```text id="e9m5my"
"La tecnología no solo conecta dispositivos; también organiza y transforma las ciudades".
```