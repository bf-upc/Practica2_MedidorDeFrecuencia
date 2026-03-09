#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

// Configuración WiFi
const char* ssid = "Frecuencimetro";
const char* password = "123456789";

// Pines
#define PULSE_INPUT_PIN 4  // Pin para la señal de entrada

// Constantes de la cola circular
#define QUEUE_SIZE 100  // Tamaño de la cola circular

// Variables para medición de frecuencia
volatile unsigned long lastTime = 0;
volatile unsigned long currentTime = 0;
volatile unsigned long timeDiff = 0;
volatile unsigned long queue[QUEUE_SIZE];
volatile int queueHead = 0;
volatile int queueTail = 0;
volatile int queueCount = 0;
volatile bool newDataAvailable = false;

// Variables para estadísticas
float freqMax = 0;
float freqMin = 999999;
float freqAvg = 0;
float freqCurrent = 0;
unsigned long lastCalculationTime = 0;

// Servidor web
AsyncWebServer server(80);

// Cola circular para almacenar tiempos entre pulsos
void addToQueue(unsigned long value) {
  int nextHead = (queueHead + 1) % QUEUE_SIZE;
  
  // Si la cola está llena, sobrescribimos el elemento más antiguo
  if (nextHead == queueTail) {
    queueTail = (queueTail + 1) % QUEUE_SIZE;
    queueCount--;
  }
  
  queue[queueHead] = value;
  queueHead = nextHead;
  queueCount++;
  newDataAvailable = true;
}

// Obtener todos los valores de la cola
void getQueueValues(unsigned long* values, int& count) {
  count = queueCount;
  int index = queueTail;
  for (int i = 0; i < count; i++) {
    values[i] = queue[index];
    index = (index + 1) % QUEUE_SIZE;
  }
}

// ISR para detectar flancos de subida
void IRAM_ATTR pulseInterrupt() {
  currentTime = micros();
  
  if (lastTime != 0) {
    timeDiff = currentTime - lastTime;
    if (timeDiff > 0) {
      addToQueue(timeDiff);
    }
  }
  
  lastTime = currentTime;
}

// Calcular estadísticas de frecuencia
void calculateFrequencies() {
  if (queueCount == 0) {
    freqMax = 0;
    freqMin = 0;
    freqAvg = 0;
    freqCurrent = 0;
    return;
  }
  
  // Obtener copia de los valores actuales
  unsigned long values[QUEUE_SIZE];
  int count;
  getQueueValues(values, count);
  
  if (count == 0) return;
  
  // Calcular frecuencias
  float sum = 0;
  freqMax = 0;
  freqMin = 999999;
  
  for (int i = 0; i < count; i++) {
    float freq = 1000000.0 / values[i];  // Convertir microsegundos a Hz
    
    sum += freq;
    
    if (freq > freqMax) {
      freqMax = freq;
    }
    if (freq < freqMin) {
      freqMin = freq;
    }
    
    // Último valor (más reciente)
    if (i == count - 1) {
      freqCurrent = freq;
    }
  }
  
  freqAvg = sum / count;
}

// Configurar servidor web
void setupWebServer() {
  // Página principal
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta charset="UTF-8">
    <title>Frecuencímetro ESP32</title>
    <style>
        body { font-family: Arial; text-align: center; margin-top: 50px; background-color: #f0f0f0; }
        .container { max-width: 800px; margin: 0 auto; background-color: white; padding: 20px; border-radius: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.1); }
        .stats { display: flex; flex-wrap: wrap; justify-content: center; gap: 20px; margin: 30px 0; }
        .stat-card { background: #4CAF50; color: white; padding: 20px; border-radius: 8px; min-width: 150px; }
        .stat-card.min { background: #f44336; }
        .stat-card.avg { background: #2196F3; }
        .stat-card.max { background: #4CAF50; }
        .stat-card.current { background: #FF9800; }
        .value { font-size: 32px; font-weight: bold; }
        .label { font-size: 14px; margin-top: 5px; }
        .graph-container { margin: 30px 0; height: 300px; }
        canvas { border: 1px solid #ddd; border-radius: 5px; background: white; }
        .update-info { color: #666; margin-top: 20px; font-size: 12px; }
        h1 { color: #333; }
    </style>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
</head>
<body>
    <div class="container">
        <h1>Frecuencímetro ESP32</h1>
        <p>Señal de entrada en pin GPIO4</p>
        
        <div class="stats">
            <div class="stat-card current">
                <div class="value" id="freqCurrent">0.00</div>
                <div class="label">Frecuencia Actual (Hz)</div>
            </div>
            <div class="stat-card avg">
                <div class="value" id="freqAvg">0.00</div>
                <div class="label">Frecuencia Promedio (Hz)</div>
            </div>
            <div class="stat-card min">
                <div class="value" id="freqMin">0.00</div>
                <div class="label">Frecuencia Mínima (Hz)</div>
            </div>
            <div class="stat-card max">
                <div class="value" id="freqMax">0.00</div>
                <div class="label">Frecuencia Máxima (Hz)</div>
            </div>
        </div>
        
        <div class="graph-container">
            <canvas id="freqChart"></canvas>
        </div>
        
        <div class="update-info">
            Última actualización: <span id="updateTime">-</span>
        </div>
    </div>

    <script>
        let freqChart;
        const maxDataPoints = 50;
        let timestamps = [];
        let freqData = [];

        function initChart() {
            const ctx = document.getElementById('freqChart').getContext('2d');
            freqChart = new Chart(ctx, {
                type: 'line',
                data: {
                    labels: [],
                    datasets: [{
                        label: 'Frecuencia (Hz)',
                        data: [],
                        borderColor: '#2196F3',
                        backgroundColor: 'rgba(33, 150, 243, 0.1)',
                        borderWidth: 2,
                        fill: true,
                        tension: 0.4
                    }]
                },
                options: {
                    responsive: true,
                    maintainAspectRatio: false,
                    animation: { duration: 0 },
                    scales: {
                        y: {
                            beginAtZero: true,
                            title: { display: true, text: 'Frecuencia (Hz)' }
                        },
                        x: {
                            title: { display: true, text: 'Muestras' }
                        }
                    }
                }
            });
        }

        function updateData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    // Actualizar valores
                    document.getElementById('freqCurrent').innerHTML = data.current.toFixed(2);
                    document.getElementById('freqAvg').innerHTML = data.avg.toFixed(2);
                    document.getElementById('freqMin').innerHTML = data.min.toFixed(2);
                    document.getElementById('freqMax').innerHTML = data.max.toFixed(2);
                    
                    // Actualizar gráfico
                    if (data.history && data.history.length > 0) {
                        timestamps = data.history.map((_, i) => i);
                        freqData = data.history;
                        
                        // Mantener solo los últimos maxDataPoints
                        if (freqData.length > maxDataPoints) {
                            freqData = freqData.slice(-maxDataPoints);
                            timestamps = timestamps.slice(-maxDataPoints);
                        }
                        
                        freqChart.data.labels = timestamps;
                        freqChart.data.datasets[0].data = freqData;
                        freqChart.update();
                    }
                    
                    document.getElementById('updateTime').innerHTML = new Date().toLocaleTimeString();
                })
                .catch(error => console.error('Error:', error));
        }

        window.onload = function() {
            initChart();
            updateData();
            setInterval(updateData, 500); // Actualizar cada 500ms
        };
    </script>
</body>
</html>
    )rawliteral";
    
    request->send(200, "text/html", html);
  });

  // Endpoint para datos JSON
  server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request){
    calculateFrequencies();
    
    // Obtener historial de frecuencias
    unsigned long values[QUEUE_SIZE];
    int count;
    getQueueValues(values, count);
    
    float history[count];
    for (int i = 0; i < count; i++) {
      history[i] = 1000000.0 / values[i];
    }
    
    // Crear JSON
    DynamicJsonDocument doc(2048);
    doc["current"] = freqCurrent;
    doc["avg"] = freqAvg;
    doc["min"] = freqMin;
    doc["max"] = freqMax;
    
    JsonArray historyArray = doc.createNestedArray("history");
    for (int i = 0; i < count; i++) {
      historyArray.add(history[i]);
    }
    
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  server.begin();
}

void setup() {
  Serial.begin(115200);
  Serial.println("Iniciando Frecuencímetro...");
  
  // Configurar pin de entrada con pull-up
  pinMode(PULSE_INPUT_PIN, INPUT_PULLUP);
  
  // Configurar interrupción para flanco de subida
  attachInterrupt(digitalPinToInterrupt(PULSE_INPUT_PIN), pulseInterrupt, RISING);
  
  // Configurar WiFi como Access Point
  WiFi.softAP(ssid, password);
  Serial.print("Punto de acceso iniciado. IP: ");
  Serial.println(WiFi.softAPIP());
  
  // Iniciar servidor web
  setupWebServer();
  
  lastCalculationTime = micros();
}

void loop() {
  // Calcular estadísticas cada cierto tiempo (opcional)
  if (micros() - lastCalculationTime > 1000000) {  // Cada segundo
    calculateFrequencies();
    lastCalculationTime = micros();
  }
  
  delay(10);  // Pequeña pausa para no saturar el loop
}