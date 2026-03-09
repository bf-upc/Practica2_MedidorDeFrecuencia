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

// Interrupción
void IRAM_ATTR pulseInterrupt() {
  unsigned long now = micros();
  if (lastTime != 0) {
    timeDiff = now - lastTime;
    if (timeDiff > 10) {  // Filtrar ruido
      pulseDetected = true;
    }
  }
  lastTime = now;
}

// Calcular estadísticas
void updateStats() {
  if (currentFrequency > 0) {
    // Actualizar min/max
    if (currentFrequency < minFreq) minFreq = currentFrequency;
    if (currentFrequency > maxFreq) maxFreq = currentFrequency;
    
    // Guardar en historial
    freqHistory[historyIndex] = currentFrequency;
    historyIndex = (historyIndex + 1) % 20;
    
    // Calcular promedio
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

// Página principal con JavaScript para actualizar datos
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Frecuencímetro ESP32</title>
    <style>
        body { font-family: Arial; text-align: center; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); margin: 0; padding: 20px; min-height: 100vh; color: white; }
        .container { max-width: 600px; margin: 0 auto; background: rgba(255,255,255,0.95); padding: 30px; border-radius: 20px; box-shadow: 0 10px 30px rgba(0,0,0,0.3); color: #333; }
        h1 { margin-bottom: 30px; }
        .freq-display { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white; padding: 30px; border-radius: 15px; margin: 20px 0; }
        .freq-value { font-size: 72px; font-weight: bold; }
        .freq-label { font-size: 18px; opacity: 0.9; }
        .stats { display: grid; grid-template-columns: repeat(3, 1fr); gap: 15px; margin: 30px 0; }
        .stat-card { background: #f7fafc; padding: 15px; border-radius: 10px; }
        .stat-value { font-size: 24px; font-weight: bold; color: #667eea; }
        .stat-label { font-size: 12px; color: #718096; }
        .status { padding: 10px; border-radius: 5px; margin: 20px 0; font-weight: bold; }
        .status.active { background: #c6f6d5; color: #22543d; }
        .status.inactive { background: #fed7d7; color: #742a2a; }
        .footer { color: #a0aec0; font-size: 12px; margin-top: 20px; }
    </style>
</head>
<body>
    <div class="container">
        <h1>📊 FRECUENCÍMETRO ESP32</h1>
        
        <div class="freq-display">
            <div class="freq-label">FRECUENCIA ACTUAL</div>
            <div class="freq-value" id="freq">0.00</div>
            <div>Hertz (Hz)</div>
        </div>
        
        <div class="stats">
            <div class="stat-card">
                <div class="stat-value" id="avg">0.00</div>
                <div class="stat-label">PROMEDIO</div>
            </div>
            <div class="stat-card">
                <div class="stat-value" id="min">0.00</div>
                <div class="stat-label">MÍNIMA</div>
            </div>
            <div class="stat-card">
                <div class="stat-value" id="max">0.00</div>
                <div class="stat-label">MÁXIMA</div>
            </div>
        </div>
        
        <div id="status" class="status inactive">
            ⏳ ESPERANDO SEÑAL EN GPIO4
        </div>
        
        <div class="footer">
            <span id="time">-</span> | Conecta D1 (ESP8266) a GPIO4
        </div>
    </div>

    <script>
        function updateData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    // Actualizar todos los elementos
                    document.getElementById('freq').innerHTML = data.current.toFixed(2);
                    document.getElementById('avg').innerHTML = data.avg.toFixed(2);
                    document.getElementById('min').innerHTML = data.min.toFixed(2);
                    document.getElementById('max').innerHTML = data.max.toFixed(2);
                    document.getElementById('time').innerHTML = new Date().toLocaleTimeString();
                    
                    // Actualizar estado
                    const status = document.getElementById('status');
                    if (data.current > 0) {
                        status.className = 'status active';
                        status.innerHTML = '✅ SEÑAL DETECTADA: ' + data.current.toFixed(2) + ' Hz';
                    } else {
                        status.className = 'status inactive';
                        status.innerHTML = '⏳ ESPERANDO SEÑAL EN GPIO4';
                    }
                })
                .catch(error => {
                    console.error('Error:', error);
                    document.getElementById('status').innerHTML = '❌ ERROR DE CONEXIÓN';
                });
        }

        // Actualizar cada 200ms
        setInterval(updateData, 200);
        
        // Actualizar al cargar la página
        window.onload = updateData;
    </script>
</body>
</html>
)rawliteral";
  
  server.send(200, "text/html", html);
}

// Endpoint para datos JSON
void handleData() {
  String json = "{";
  json += "\"current\":" + String(currentFrequency) + ",";
  json += "\"avg\":" + String(avgFreq) + ",";
  json += "\"min\":" + String(minFreq == 999999 ? 0 : minFreq) + ",";
  json += "\"max\":" + String(maxFreq);
  json += "}";
  
  server.send(200, "application/json", json);
  Serial.println("Datos enviados: " + json); // Debug
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n=== FRECUENCÍMETRO ESP32 ===");
  
  // Configurar pin
  pinMode(PULSE_INPUT_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PULSE_INPUT_PIN), pulseInterrupt, RISING);
  
  // WiFi
  WiFi.softAP(ssid, password);
  Serial.print("📡 IP: ");
  Serial.println(WiFi.softAPIP());
  
  // Rutas del servidor
  server.on("/", handleRoot);
  server.on("/data", handleData);
  
  server.begin();
  Serial.println("🌍 Servidor: http://192.168.4.1");
  Serial.println("=================================");
}

void loop() {
  server.handleClient();
  
  // Procesar pulsos
  if (pulseDetected) {
    pulseDetected = false;
    if (timeDiff > 0) {
      currentFrequency = 1000000.0 / timeDiff;
      Serial.print("📊 Frecuencia: ");
      Serial.print(currentFrequency);
      Serial.println(" Hz");
      
      // Actualizar estadísticas
      updateStats();
    }
  }
  
  delay(1);
}