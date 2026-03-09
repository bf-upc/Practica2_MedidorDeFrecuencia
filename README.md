# 📊 Frecuencímetro ESP32 con Interfaz Web

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-blue)](https://platformio.org/)
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

Frecuencímetro de alta precisión para ESP32 que mide la frecuencia de señales digitales y muestra los resultados en tiempo real a través de una interfaz web responsive. El dispositivo crea su propia red WiFi, permitiendo el acceso desde cualquier dispositivo sin necesidad de conexión a internet.

---

## 📋 Características

- ✅ **Medición precisa**: Utiliza interrupciones hardware con resolución de microsegundos
- ✅ **Estadísticas en tiempo real**: Frecuencia actual, máxima, mínima y promedio
- ✅ **Interfaz web moderna**: Gráfico dinámico y tarjetas de información actualizadas cada 500ms
- ✅ **Cola circular**: Almacena las últimas 100 mediciones para análisis histórico
- ✅ **Autónomo**: Genera su propio punto de acceso WiFi
- ✅ **Fácil de usar**: Solo conectar la señal y visualizar los datos

---

## 🛠️ Componentes necesarios

| Componente | Cantidad |
|------------|----------|
| ESP32 (cualquier modelo) | 1 |
| Cables jumper | 2 |
| Fuente de alimentación (USB) | 1 |
| Señal a medir (0-3.3V, onda cuadrada) | - |

---

## 📁 Estructura del proyecto

```
frecuencimetro-esp32/
├── src/
│   └── main.cpp              # Código principal del frecuencímetro
├── platformio.ini             # Configuración de PlatformIO
├── README.md                   # Documentación del proyecto
└── LICENSE                     # Licencia MIT
```

---

## ⚙️ Configuración del entorno

### 1. Instalar PlatformIO

**Opción A - PlatformIO IDE (VSCode):**
1. Instalar [Visual Studio Code](https://code.visualstudio.com/)
2. Abrir VSCode e instalar la extensión **PlatformIO IDE**
3. Reiniciar VSCode

**Opción B - PlatformIO Core (CLI):**
```bash
pip install platformio
```

### 2. Clonar el repositorio

```bash
git clone https://github.com/tuusuario/frecuencimetro-esp32.git
cd frecuencimetro-esp32
```

### 3. Configuración de platformio.ini

Crea el archivo `platformio.ini` en la raíz del proyecto:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200

; Optimizaciones para evitar errores
build_unflags = -flto
build_flags = 
    -DCORE_DEBUG_LEVEL=0
    -fpermissive

; Librerías necesarias (versiones compatibles)
lib_deps = 
    mathieucarbou/ESPAsyncWebServer@3.3.1
    ottowinter/AsyncTCP-esphome@2.1.3
    bblanchon/ArduinoJson@6.21.5
```

---

## 🔌 Conexiones

### Diagrama de conexión

```
    ESP32              Señal a medir
  ┌─────────┐
  │ GPIO4   ├────────── Entrada de señal
  │         │
  │ GND     ├────────── GND (común)
  └─────────┘
```

### Tabla de conexiones

| ESP32 | Señal externa |
|-------|---------------|
| GPIO4 | Entrada de señal (0-3.3V) |
| GND | GND (tierra común) |

⚠️ **Importante**: 
- La señal debe ser de **0-3.3V** (niveles lógicos del ESP32)
- Si tu señal es de **5V**, usa un **divisor de voltaje** (resistencias de 10kΩ y 20kΩ)
- La señal debe ser **onda cuadrada** (digital)

---

## 📥 Instalación del firmware

### Compilar y subir

```bash
# 1. Compilar el proyecto
pio run

# 2. Subir a la placa ESP32
pio run --target upload

# 3. Ver el monitor serial (opcional)
pio device monitor
```

### Si tienes problemas

```bash
# Limpiar caché y dependencias
rm -rf .pio
pio system prune --force

# Recompilar
pio run
```

---

## 🚀 Uso del frecuencímetro

### Paso a paso

1. **Alimenta el ESP32** (conectar vía USB)
2. **Espera 10 segundos** a que inicie el sistema
3. **Conéctate a la red WiFi** creada:
   - **SSID:** `Frecuencimetro`
   - **Contraseña:** `123456789`
4. **Abre un navegador** en tu dispositivo conectado
5. **Ingresa la dirección:** `http://192.168.4.1`
6. **Conecta la señal** a medir al pin GPIO4
7. **Visualiza los datos** en tiempo real

---

## 💻 Interfaz web

### Vista principal

La interfaz web consta de:

```
┌─────────────────────────────────────┐
│      FRECUENCÍMETRO ESP32           │
├─────────────────────────────────────┤
│                                      │
│  ┌──────────┐  ┌──────────┐        │
│  │ Actual   │  │ Promedio │        │
│  │ 1,234 Hz │  │ 1,200 Hz │        │
│  └──────────┘  └──────────┘        │
│                                      │
│  ┌──────────┐  ┌──────────┐        │
│  │ Mínima   │  │ Máxima   │        │
│  │ 1,100 Hz │  │ 1,350 Hz │        │
│  └──────────┘  └──────────┘        │
│                                      │
│  ┌─────────────────────────────┐   │
│  │          GRÁFICO            │   │
│  │     📈 (en tiempo real)     │   │
│  └─────────────────────────────┘   │
│                                      │
│  Actualizado: 12:34:56              │
└─────────────────────────────────────┘
```

### Elementos de la interfaz

| Elemento | Descripción | Color |
|----------|-------------|-------|
| **Frecuencia Actual** | Último valor medido | 🟠 Naranja |
| **Frecuencia Promedio** | Media de las últimas 100 mediciones | 🔵 Azul |
| **Frecuencia Mínima** | Valor más bajo registrado | 🔴 Rojo |
| **Frecuencia Máxima** | Valor más alto registrado | 🟢 Verde |
| **Gráfico** | Evolución de las últimas 50 mediciones | 📊 Azul |

### Actualización
- La página se actualiza **automáticamente cada 500ms**
- El gráfico muestra la **tendencia** de la frecuencia
- La cola circular guarda **100 mediciones**

---

## 📐 Principio de funcionamiento

### Medición de frecuencia

```
Señal de entrada ──┬──┐                 ┌──┬──
                    │  │                 │  │
                   ─┴──┴─────────────────┴──┴──
                    t₀  t₁                t₂  t₃
                    
Frecuencia = 1 / (t₁ - t₀)  [en segundos]
```

El sistema mide el **tiempo entre flancos de subida** de la señal:

1. Cada vez que la señal sube (flanco ascendente), se activa una **interrupción**
2. Se registra el tiempo actual en **microsegundos** (µs)
3. Se calcula la diferencia con el tiempo anterior
4. La frecuencia se calcula como:  
   `Frecuencia (Hz) = 1,000,000 / tiempo (µs)`

### Flujo de datos

```
┌──────────────┐
│ Señal de     │
│ entrada      │
└──────┬───────┘
       ↓
┌──────────────┐
│ Interrupción │
│ (RISING)     │
└──────┬───────┘
       ↓
┌──────────────┐
│ Medir tiempo │
│ (micros())   │
└──────┬───────┘
       ↓
┌──────────────┐
│ Cola circular│
│ (100 valores)│
└──────┬───────┘
       ↓
┌──────────────┐
│ Calcular     │
│ estadísticas │
└──────┬───────┘
       ↓
┌──────────────┐
│ Servidor Web │
│ (JSON + HTML)│
└──────────────┘
```

---

## 📊 Especificaciones técnicas

### Rango de medición

| Parámetro | Valor | Notas |
|-----------|-------|-------|
| **Frecuencia mínima** | ~1 Hz | Limitado por desbordamiento de timer |
| **Frecuencia máxima** | ~100 kHz | Limitado por velocidad de interrupción |
| **Resolución** | 1 µs | Precisión del timer del ESP32 |
| **Precisión** | ±0.1% | Depende del cristal del ESP32 |

### Consumo de recursos

| Recurso | Uso | Detalle |
|---------|-----|---------|
| **Memoria RAM** | ~50 KB | Cola circular + buffers web |
| **Flash** | ~800 KB | Código + librerías |
| **CPU** | ~5% | Procesamiento de interrupciones |

---

## 🔬 Ejemplos de aplicación

### 1. Medición de RPM de un motor

```
Sensor Hall ──┬── Amplificador ──┬── GPIO4
              └── Divisor (si 5V) ──┘

RPM = Frecuencia (Hz) × 60
Ejemplo: 30 Hz × 60 = 1800 RPM
```

### 2. Generador de señales

```
Generador de    ──┬── Divisor    ──┬── GPIO4
funciones (5V)    └── 10k/20k      ──┘
```

### 3. Sensor de velocidad

```
Sensor óptico ──┬── Comparador ──┬── GPIO4
(Encoder)       └── LM393         ──┘
```

---

## 🐛 Solución de problemas

### Problema: No se conecta al WiFi
**Solución:** Esperar 10 segundos después de alimentar, buscar red "Frecuencimetro"

### Problema: No muestra datos en la web
**Solución:** Verificar que la señal llegue al GPIO4 (usar osciloscopio o LED)

### Problema: Valores inestables
**Solución:** 
- Usar pull-up en GPIO4 (ya incluido en código)
- Añadir capacitor de 100nF entre señal y GND
- Verificar niveles de voltaje (0-3.3V)

### Problema: Error de compilación
**Solución:** Usar las versiones exactas de librerías del platformio.ini

---

## 📝 Licencia

Este proyecto está bajo la licencia MIT. Ver archivo [LICENSE](LICENSE) para más detalles.

---

## 🤝 Contribuciones

Las contribuciones son bienvenidas. Por favor:

1. Fork el proyecto
2. Crea tu rama (`git checkout -b feature/mejora`)
3. Commit cambios (`git commit -am 'Añadir mejora'`)
4. Push a la rama (`git push origin feature/mejora`)
5. Abre un Pull Request

---

## 📧 Contacto

**Autor:** Tu Nombre  
**Email:** tu@email.com  
**GitHub:** [@tugithub](https://github.com/tugithub)  
**Proyecto:** [github.com/tugithub/frecuencimetro-esp32](https://github.com/tugithub/frecuencimetro-esp32)

---

## 🙏 Agradecimientos

- [ESP32 Community](https://esp32.com/)
- [PlatformIO](https://platformio.org/)
- [Chart.js](https://www.chartjs.org/) para las gráficas

---

## ⭐ ¡Apoya el proyecto!

Si te ha sido útil este proyecto, ¡no olvides darle una estrella en GitHub! ⭐

---

**Hecho con ❤️ para la comunidad maker**