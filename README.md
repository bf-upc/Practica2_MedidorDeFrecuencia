📊 FRECUENCÍMETRO ESP32 CON INTERFAZ WEB

https://img.shields.io/badge/ESP32-Frecuenc%C3%ADmetro-blue
https://img.shields.io/badge/PlatformIO-IDE-orange
https://img.shields.io/badge/License-MIT-green

Frecuencímetro de alta precisión basado en ESP32 que mide la frecuencia de señales digitales y muestra los resultados en tiempo real a través de una interfaz web. El dispositivo crea su propia red WiFi, permitiendo el acceso desde cualquier dispositivo móvil o PC sin necesidad de conexión a internet.
📋 CARACTERÍSTICAS

    ✅ Medición precisa: Utiliza interrupciones hardware con resolución de microsegundos

    ✅ Interfaz web responsive: Diseño moderno que se adapta a móviles y desktop

    ✅ Estadísticas en tiempo real: Frecuencia actual, promedio, mínima y máxima

    ✅ Actualización automática: Los datos se refrescan cada 200ms

    ✅ Red WiFi propia: Crea su propio punto de acceso (Access Point)

    ✅ Fácil de usar: Solo conectar la señal y visualizar los datos

    ✅ Debug por puerto serial: Muestra las lecturas en tiempo real

🛠️ COMPONENTES NECESARIOS
Componente	Cantidad	Descripción
ESP32 (cualquier modelo)	1	Placa de desarrollo
Cables jumper	2	Conexiones
Fuente USB	1	Alimentación 5V
Señal a medir	-	Onda cuadrada 0-3.3V
🔌 CONEXIONES
text

    SEÑAL EXTERNA              ESP32
    ┌────────────┐          ┌─────────┐
    │            │          │         │
    │ Señal      ├──────────┤ GPIO4   │
    │            │          │         │
    │ GND        ├──────────┤ GND     │
    │            │          │         │
    └────────────┘          └─────────┘

Pinout detallado:
Pin ESP32	Conexión
GPIO4	Entrada de señal (0-3.3V)
GND	Tierra común con la señal

⚠️ IMPORTANTE:

    La señal debe ser de 0-3.3V (niveles lógicos del ESP32)

    Para señales de 5V usar un divisor de voltaje

    La señal debe ser onda cuadrada (señal digital)

📁 ESTRUCTURA DEL PROYECTO
text

frecuencimetro-esp32/
├── src/
│   └── main.cpp              # Código principal
├── platformio.ini             # Configuración de PlatformIO
├── README.md                  # Este documento
└── LICENSE                    # Licencia MIT

⚙️ CONFIGURACIÓN DEL ENTORNO
1. Instalar PlatformIO

Opción A - PlatformIO IDE (VSCode):
bash

# Instalar Visual Studio Code desde:
# https://code.visualstudio.com/
# Luego instalar la extensión "PlatformIO IDE"

Opción B - PlatformIO Core (CLI):
bash

pip install platformio

2. Clonar el repositorio
bash

git clone https://github.com/tuusuario/frecuencimetro-esp32.git
cd frecuencimetro-esp32

3. Archivo platformio.ini
ini

[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200

; Sin librerías externas necesarias
lib_deps = 

📥 INSTALACIÓN DEL FIRMWARE
Compilar y subir
bash

# Compilar el proyecto
pio run

# Subir a la placa ESP32
pio run --target upload

# Ver monitor serial
pio device monitor

Si hay problemas
bash

# Limpiar caché
rm -rf .pio
pio run

🚀 CÓMO USAR EL FRECUENCÍMETRO
Paso a paso:

    Alimenta el ESP32 (conectar vía USB)

    Espera 5 segundos a que inicie el sistema

    Conéctate a la red WiFi creada:

        SSID: Frecuencimetro

        Contraseña: 123456789

    Abre un navegador en tu dispositivo conectado

    Ingresa la dirección: http://192.168.4.1

    Conecta la señal a medir al pin GPIO4

    Visualiza los datos en tiempo real

💻 INTERFAZ WEB
Vista principal:
text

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

Elementos de la interfaz:
Elemento	Descripción	Color
Frecuencia Actual	Valor en tiempo real	Morado
Promedio	Media de las últimas 20 lecturas	Gris
Mínima	Valor más bajo registrado	Rojo (fondo)
Máxima	Valor más alto registrado	Verde (fondo)
Estado	Indicador de señal activa	Verde/Rojo
Actualización:

    La página se actualiza automáticamente cada 200ms

    Los datos se obtienen mediante peticiones AJAX al endpoint /data

    El historial guarda las últimas 20 lecturas

📡 ENDPOINTS DEL SERVIDOR WEB
Endpoint	Descripción	Ejemplo respuesta
/	Página principal HTML	Interfaz gráfica
/data	Datos JSON	{"current":1000.00,"avg":999.50,"min":998.00,"max":1001.00}
/ip	IP del dispositivo	192.168.4.1
📊 PRINCIPIO DE FUNCIONAMIENTO
Medición de frecuencia:
text

Señal:  ┌─┐  ┌─┐  ┌─┐  ┌─┐
       ─┘ └──┘ └──┘ └──┘ └──
        t₀    t₁    t₂    t₃

Frecuencia (Hz) = 1 / (t₁ - t₀) [segundos]

Flujo de datos:
text

Señal entrada → Interrupción → Cálculo de frecuencia → Estadísticas → Web
     GPIO4        RISING        F = 1,000,000 / t(µs)    Min/Max/Avg    JSON/HTML

Precisión:

    Resolución: 1 microsegundo

    Rango: 1 Hz - 100 kHz

    Precisión: ±0.1% (depende del cristal del ESP32)

🔬 EJEMPLOS DE APLICACIÓN
1. Medir RPM de un motor
cpp

// Con sensor Hall o óptico
RPM = Frecuencia (Hz) × 60
Ej: 30 Hz × 60 = 1800 RPM

2. Probar con generador ESP8266

Usa el proyecto complementario: Generador de Pulsos ESP8266
3. Medir frecuencia de red
cpp

// En países con 50Hz o 60Hz
Frecuencia esperada: 50 Hz o 60 Hz

🐛 SOLUCIÓN DE PROBLEMAS
Problema: No aparece la red WiFi

    Esperar 10 segundos después de alimentar

    Verificar que el ESP32 esté correctamente alimentado

    Reiniciar el dispositivo

Problema: No se ven datos en la web

    Verificar que la señal llegue al GPIO4 (usar LED o multímetro)

    Comprobar que GND esté conectado

    Abrir http://192.168.4.1/data para verificar JSON

Problema: Valores inestables

    Usar pull-up en GPIO4 (ya incluido en código)

    Añadir capacitor de 100nF entre señal y GND

    Verificar niveles de voltaje (máx 3.3V)

Problema: No se actualiza la web

    Abrir consola del navegador (F12) para ver errores

    Verificar que el JavaScript esté funcionando

    Probar con otro navegador