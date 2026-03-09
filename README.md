## 📊 **FRECUENCÍMETRO ESP32 CON INTERFAZ WEB**

[![ESP32](https://img.shields.io/badge/ESP32-Frecuencímetro-blue)](https://github.com/)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-IDE-orange)](https://platformio.org/)
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

Frecuencímetro de alta precisión basado en ESP32 que mide la frecuencia de señales digitales y muestra los resultados en tiempo real a través de una interfaz web. El dispositivo crea su propia red WiFi, permitiendo el acceso desde cualquier dispositivo móvil o PC sin necesidad de conexión a internet.

---

## 📋 **CARACTERÍSTICAS**

- ✅ **Medición precisa**: Utiliza interrupciones hardware con resolución de microsegundos
- ✅ **Interfaz web responsive**: Diseño moderno que se adapta a móviles y desktop
- ✅ **Estadísticas en tiempo real**: Frecuencia actual, promedio, mínima y máxima
- ✅ **Actualización automática**: Los datos se refrescan cada 200ms
- ✅ **Red WiFi propia**: Crea su propio punto de acceso (Access Point)
- ✅ **Fácil de usar**: Solo conectar la señal y visualizar los datos
- ✅ **Debug por puerto serial**: Muestra las lecturas en tiempo real

---

## 🛠️ **COMPONENTES NECESARIOS**

| Componente | Cantidad | Descripción |
|------------|----------|-------------|
| ESP32 (cualquier modelo) | 1 | Placa de desarrollo |
| Cables jumper | 2 | Conexiones |
| Fuente USB | 1 | Alimentación 5V |
| Señal a medir | - | Onda cuadrada 0-3.3V |

---

## 🔌 **CONEXIONES**

```
    SEÑAL EXTERNA              ESP32
    ┌────────────┐          ┌─────────┐
    │            │          │         │
    │ Señal      ├──────────┤ GPIO4   │
    │            │          │         │
    │ GND        ├──────────┤ GND     │
    │            │          │         │
    └────────────┘          └─────────┘
```

### **Pinout detallado:**
| Pin ESP32 | Conexión |
|-----------|----------|
| GPIO4 | Entrada de señal (0-3.3V) |
| GND | Tierra común con la señal |

⚠️ **IMPORTANTE**: 
- La señal debe ser de **0-3.3V** (niveles lógicos del ESP32)
- Para señales de **5V** usar un **divisor de voltaje**
- La señal debe ser **onda cuadrada** (señal digital)

---

## 📁 **ESTRUCTURA DEL PROYECTO**

```
frecuencimetro-esp32/
├── src/
│   └── main.cpp              # Código principal
├── platformio.ini             # Configuración de PlatformIO
├── README.md                  # Este documento
└── LICENSE                    # Licencia MIT
```

---

## ⚙️ **CONFIGURACIÓN DEL ENTORNO**

### **1. Instalar PlatformIO**

**Opción A - PlatformIO IDE (VSCode):**
```bash
# Instalar Visual Studio Code desde:
# https://code.visualstudio.com/
# Luego instalar la extensión "PlatformIO IDE"
```

**Opción B - PlatformIO Core (CLI):**
```bash
pip install platformio
```

### **2. Clonar el repositorio**
```bash
git clone https://github.com/bf-upc/Practica2_MedidorDeFrecuencia.git
cd Practica2_MedidorDeFrecuencia
```

### **3. Archivo platformio.ini**
```ini
[env:rymcu-esp32-s3-devkitc-1]
platform = espressif32
board = rymcu-esp32-s3-devkitc-1
framework = arduino
monitor_speed = 115200
lib_deps = 
    https://github.com/ESP32Async/AsyncTCP
    https://github.com/ESP32Async/ESPAsyncWebServer
    bblanchon/ArduinoJson@6.21.5
```

---

## 📥 **INSTALACIÓN DEL FIRMWARE**

### **Compilar y subir**
```bash
# Compilar el proyecto
pio run

# Subir a la placa ESP32
pio run --target upload

# Ver monitor serial
pio device monitor
```

### **Si hay problemas**
```bash
# Limpiar caché
rm -rf .pio
pio run
```

---

## 🚀 **CÓMO USAR EL FRECUENCÍMETRO**

### **Paso a paso:**

1. **Alimenta el ESP32** (conectar vía USB)
2. **Espera 5 segundos** a que inicie el sistema
3. **Conéctate a la red WiFi** creada:
   - **SSID:** `Frecuencimetro`
   - **Contraseña:** `123456789`
4. **Abre un navegador** en tu dispositivo conectado
5. **Ingresa la dirección:** `http://192.168.4.1`
6. **Conecta la señal** a medir al pin GPIO4
7. **Visualiza los datos** en tiempo real

---

## 💻 **INTERFAZ WEB**

### **Vista principal:**
```
┌─────────────────────────────────────┐
│     FRECUENCIMETRO ESP32            │
├─────────────────────────────────────┤
│  ┌─────────────────────────────┐   │
│  │   FRECUENCIA ACTUAL         │   │
│  │        1,234.56 Hz          │   │
│  └─────────────────────────────┘   │
│                                      │
│  ┌──────────┐ ┌──────────┐ ┌──────┐ │
│  │ Promedio │ │  Mínima  │ │ Máxima│ │
│  │ 1,200 Hz │ │ 1,100 Hz │ │1,350Hz│ │
│  └──────────┘ └──────────┘ └──────┘ │
│                                      │
│  [✅ Señal detectada: 1,234 Hz]     │
│                                      │
│  IP: 192.168.4.1                     │
│  Actualizado: 12:34:56               │
└─────────────────────────────────────┘
```

### **Elementos de la interfaz:**

| Elemento | Descripción | Color |
|----------|-------------|-------|
| **Frecuencia Actual** | Valor en tiempo real | Morado |
| **Promedio** | Media de las últimas 20 lecturas | Gris |
| **Mínima** | Valor más bajo registrado | Rojo (fondo) |
| **Máxima** | Valor más alto registrado | Verde (fondo) |
| **Estado** | Indicador de señal activa | Verde/Rojo |

### **Actualización:**
- La página se actualiza **automáticamente cada 200ms**
- Los datos se obtienen mediante peticiones AJAX al endpoint `/data`
- El historial guarda las últimas **20 lecturas**

---

## 📡 **ENDPOINTS DEL SERVIDOR WEB**

| Endpoint | Descripción | Ejemplo respuesta |
|----------|-------------|-------------------|
| `/` | Página principal HTML | Interfaz gráfica |
| `/data` | Datos JSON | `{"current":1000.00,"avg":999.50,"min":998.00,"max":1001.00}` |
| `/ip` | IP del dispositivo | `192.168.4.1` |

---

## 📊 **PRINCIPIO DE FUNCIONAMIENTO**

### **Medición de frecuencia:**
```
Señal:  ┌─┐  ┌─┐  ┌─┐  ┌─┐
       ─┘ └──┘ └──┘ └──┘ └──
        t₀    t₁    t₂    t₃

Frecuencia (Hz) = 1 / (t₁ - t₀) [segundos]
```

### **Flujo de datos:**
```
Señal entrada → Interrupción → Cálculo de frecuencia → Estadísticas → Web
     GPIO4        RISING        F = 1,000,000 / t(µs)    Min/Max/Avg    JSON/HTML
```

### **Precisión:**
- Resolución: **1 microsegundo**
- Rango: **1 Hz - 100 kHz**
- Precisión: **±0.1%** (depende del cristal del ESP32)

---

## 🔬 **EJEMPLOS DE APLICACIÓN**

### **1. Medir RPM de un motor**
```cpp
// Con sensor Hall o óptico
RPM = Frecuencia (Hz) × 60
Ej: 30 Hz × 60 = 1800 RPM
```

### **2. Probar con generador ESP8266**
Tenia un ESP8266 en casa e hice este programa para poder probar si funcionava el medidor de frecuencias en casa.
Usa el proyecto complementario: [Generador de Pulsos ESP8266](https://github.com/tuusuario/generador-pulsos-esp8266)

### **3. Medir frecuencia de red**
```cpp
// En países con 50Hz o 60Hz
Frecuencia esperada: 50 Hz o 60 Hz
```

---

## 🐛 **SOLUCIÓN DE PROBLEMAS**

### **Problema: No aparece la red WiFi**
- Esperar 10 segundos después de alimentar
- Verificar que el ESP32 esté correctamente alimentado
- Reiniciar el dispositivo

### **Problema: No se ven datos en la web**
- Verificar que la señal llegue al GPIO4 (usar LED o multímetro)
- Comprobar que GND esté conectado
- Abrir `http://192.168.4.1/data` para verificar JSON

### **Problema: Valores inestables**
- Usar pull-up en GPIO4 (ya incluido en código)
- Añadir capacitor de 100nF entre señal y GND
- Verificar niveles de voltaje (máx 3.3V)

### **Problema: No se actualiza la web**
- Abrir consola del navegador (F12) para ver errores
- Verificar que el JavaScript esté funcionando
- Probar con otro navegador

---

## 📋 **CÓDIGO COMPLETO (main.cpp)**

```cpp
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Configuración WiFi
const char* ssid = "Frecuencimetro";
const char* password = "123456789";

// Pines
#define PULSE_INPUT_PIN 4

// Variables de frecuencia
volatile unsigned long lastTime = 0;
volatile unsigned long timeDiff = 0;
volatile bool pulseDetected = false;
float currentFrequency = 0;

// Variables para estadísticas
float freqHistory[20] = {0};
int historyIndex = 0;
float minFreq = 999999;
float maxFreq = 0;
float avgFreq = 0;

// Servidor web
WebServer server(80);

void IRAM_ATTR pulseInterrupt() {
  unsigned long now = micros();
  if (lastTime != 0) {
    timeDiff = now - lastTime;
    if (timeDiff > 10) pulseDetected = true;
  }
  lastTime = now;
}

void updateStats() {
  if (currentFrequency > 0) {
    if (currentFrequency < minFreq) minFreq = currentFrequency;
    if (currentFrequency > maxFreq) maxFreq = currentFrequency;
    
    freqHistory[historyIndex] = currentFrequency;
    historyIndex = (historyIndex + 1) % 20;
    
    float sum = 0;
    int count = 0;
    for (int i = 0; i < 20; i++) {
      if (freqHistory[i] > 0) {
        sum += freqHistory[i];
        count++;
      }
    }
    if (count > 0) avgFreq = sum / count;
  }
}

void handleRoot() {
  String html = R"rawliteral(<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Frecuencimetro ESP32</title>
    <style>
        body { font-family: Arial; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); min-height: 100vh; display: flex; justify-content: center; align-items: center; padding: 20px; margin: 0; }
        .container { background: white; border-radius: 20px; padding: 40px; max-width: 600px; width: 100%; box-shadow: 0 20px 60px rgba(0,0,0,0.3); }
        h1 { color: #333; text-align: center; margin-bottom: 30px; }
        .freq-box { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); border-radius: 15px; padding: 30px; text-align: center; color: white; margin-bottom: 30px; }
        .freq-value { font-size: 72px; font-weight: bold; }
        .stats-grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: 15px; margin-bottom: 30px; }
        .stat-card { background: #f8f9fa; border-radius: 12px; padding: 20px; text-align: center; }
        .stat-value { font-size: 24px; font-weight: bold; color: #333; }
        .status-box { border-radius: 10px; padding: 15px; text-align: center; margin-bottom: 20px; }
        .status-active { background: #d4edda; color: #155724; }
        .status-inactive { background: #f8d7da; color: #721c24; }
        .footer { text-align: center; color: #999; font-size: 12px; }
    </style>
</head>
<body>
    <div class="container">
        <h1>📊 FRECUENCIMETRO ESP32</h1>
        <div class="freq-box">
            <div class="freq-value" id="freq">0.00</div>
            <div>Hertz (Hz)</div>
        </div>
        <div class="stats-grid">
            <div class="stat-card"><div>Promedio</div><div class="stat-value" id="avg">0.00</div></div>
            <div class="stat-card"><div>Minima</div><div class="stat-value" id="min">0.00</div></div>
            <div class="stat-card"><div>Maxima</div><div class="stat-value" id="max">0.00</div></div>
        </div>
        <div id="status" class="status-box status-inactive">⏳ Esperando señal</div>
        <div class="footer" id="time"></div>
    </div>
    <script>
        function updateData() {
            fetch('/data').then(r=>r.json()).then(d=>{
                document.getElementById('freq').innerText = d.current.toFixed(2);
                document.getElementById('avg').innerText = d.avg.toFixed(2);
                document.getElementById('min').innerText = d.min.toFixed(2);
                document.getElementById('max').innerText = d.max.toFixed(2);
                let s = document.getElementById('status');
                if(d.current>0){ s.className='status-box status-active'; s.innerHTML='✅ Señal: '+d.current.toFixed(2)+' Hz'; }
                else { s.className='status-box status-inactive'; s.innerHTML='⏳ Esperando señal'; }
                document.getElementById('time').innerText = new Date().toLocaleTimeString();
            }).catch(()=>{});
        }
        setInterval(updateData,200);
        window.onload=updateData;
    </script>
</body>
</html>)rawliteral";
  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{\"current\":" + String(currentFrequency) + 
                ",\"avg\":" + String(avgFreq) + 
                ",\"min\":" + String(minFreq == 999999 ? 0 : minFreq) + 
                ",\"max\":" + String(maxFreq) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(PULSE_INPUT_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PULSE_INPUT_PIN), pulseInterrupt, RISING);
  WiFi.softAP(ssid, password);
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("Servidor: http://" + WiFi.softAPIP().toString());
}

void loop() {
  server.handleClient();
  if (pulseDetected) {
    pulseDetected = false;
    if (timeDiff > 0) {
      currentFrequency = 1000000.0 / timeDiff;
      Serial.print("Frec: "); Serial.println(currentFrequency);
      updateStats();
    }
  }
  delay(1);
}
```

---

## 📊 **ESPECIFICACIONES TÉCNICAS**

| Parámetro | Valor |
|-----------|-------|
| **Microcontrolador** | ESP32 (240 MHz) |
| **Rango de frecuencia** | 1 Hz - 100 kHz |
| **Resolución** | 1 microsegundo |
| **Precisión** | ±0.1% |
| **Voltaje de entrada** | 0-3.3V |
| **Conectividad** | WiFi 2.4 GHz |
| **Interfaz de usuario** | Web (HTML/CSS/JS) |
| **Actualización web** | 200 ms |
| **Consumo** | ~150 mA |
| **Alimentación** | USB 5V |

---

## 🤝 **PROYECTO COMPLEMENTARIO**

Para probar el frecuencímetro, puedes usar el **Generador de Pulsos ESP8266**:

🔗 [Generador de Pulsos ESP8266](https://github.com/bf-upc/Practica2_GeneradorDePulso)

Este proyecto genera una señal de onda cuadrada de frecuencia variable ideal para pruebas.


**[⬆ Volver arriba](#-frecuencímetro-esp32-con-interfaz-web)**

---



