#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

// ========== НАСТРОЙКИ WiFi ==========
const char* ssid = "POISK_LAN";
const char* password = "All1gat0r99";  // ← ВСТАВЬТЕ ПАРОЛЬ!

// ========== НАСТРОЙКИ SERIAL2 ==========
#define SERIAL2_RX 16  // GPIO16 → RX2
#define SERIAL2_TX 17  // GPIO17 → TX2
#define SERIAL2_BAUD 115200

WebServer server(80);

// ========== HTML-ИНТЕРФЕЙС (встроенный) ==========
const char* html_page = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>🤖 Робот-манипулятор</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; }
    body { 
      font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
      background: linear-gradient(135deg, #1a1a2e 0%, #16213e 100%);
      color: #eee; padding: 10px; min-height: 100vh;
    }
    .header { 
      text-align: center; padding: 15px; 
      background: rgba(255,255,255,0.1); border-radius: 12px; margin-bottom: 15px;
    }
    .header h1 { font-size: 1.4rem; margin-bottom: 5px; }
    .status { font-size: 0.9rem; color: #00d4aa; }
    
    .mode-switch { 
      display: flex; gap: 10px; margin-bottom: 15px; 
      justify-content: center; flex-wrap: wrap;
    }
    .mode-btn {
      flex: 1; min-width: 120px; padding: 12px; border: none;
      border-radius: 10px; font-weight: bold; font-size: 1rem;
      cursor: pointer; transition: all 0.2s;
    }
    .mode-man { background: #6c5ce7; color: white; }
    .mode-plat { background: #00b894; color: white; }
    .mode-btn.active { box-shadow: 0 0 0 3px #fff, 0 0 15px currentColor; }
    .mode-btn:active { transform: scale(0.98); }

    .speed-selector { 
      display: grid; grid-template-columns: repeat(5, 1fr); 
      gap: 8px; margin-bottom: 15px; 
    }
    .speed-btn {
      padding: 10px 5px; border: 2px solid #555; border-radius: 8px;
      background: #2d3436; color: #fff; font-weight: bold;
      cursor: pointer; transition: all 0.15s;
    }
    .speed-btn.active { border-color: #00d4aa; background: #00b894; }
    .speed-btn:active { transform: scale(0.95); }

    .controls-grid {
      display: grid; grid-template-columns: repeat(4, 1fr);
      gap: 10px; margin-bottom: 15px;
    }
    .ctrl-btn {
      padding: 15px 5px; border: none; border-radius: 10px;
      background: #636e72; color: white; font-weight: bold;
      font-size: 1.1rem; cursor: pointer; transition: all 0.15s;
      min-height: 55px;
    }
    .ctrl-btn:active { transform: scale(0.95); filter: brightness(1.2); }
    .ctrl-btn.stop { 
      grid-column: span 4; background: #d63031; font-size: 1.3rem; 
    }
    
    .platform-controls .ctrl-btn { background: #0984e3; }
    .platform-controls .ctrl-btn.stop { background: #d63031; }

    .log-panel {
      background: rgba(0,0,0,0.3); border-radius: 10px; 
      padding: 10px; font-family: monospace; font-size: 0.85rem;
      max-height: 120px; overflow-y: auto; margin-top: 10px;
    }
    .log-entry { color: #74b9ff; margin: 2px 0; }
    
    @media (max-width: 400px) {
      .controls-grid { grid-template-columns: repeat(3, 1fr); }
      .ctrl-btn.stop { grid-column: span 3; }
    }
  </style>
</head>
<body>
  <div class="header">
    <h1>🤖 Управление роботом</h1>
    <div class="status" id="ipDisplay">IP: <span id="ip"></span></div>
  </div>

  <div class="mode-switch">
    <button class="mode-btn mode-man active" onclick="setMode('A')">🦾 Манипулятор</button>
    <button class="mode-btn mode-plat" onclick="setMode('P')">🚗 Платформа</button>
  </div>

  <div style="text-align:center; margin-bottom:8px; font-size:0.9rem;">⚡ Скорость:</div>
  <div class="speed-selector" id="speedPanel">
    <!-- Кнопки скорости генерируются JS -->
  </div>

  <div id="manipulatorPanel" class="controls-grid">
    <button class="ctrl-btn" onclick="send('F')" title="Плечо вверх">⬆️</button>
    <button class="ctrl-btn" onclick="send('T')" title="Локоть вверх">🦴⬆️</button>
    <button class="ctrl-btn" onclick="send('C')" title="Кисть 1 вверх">✋⬆️</button>
    <button class="ctrl-btn" onclick="send('L')" title="Кисть 2 вверх">🤚⬆️</button>
    
    <button class="ctrl-btn" onclick="send('B')" title="Плечо вниз">⬇️</button>
    <button class="ctrl-btn" onclick="send('X')" title="Локоть вниз">🦴⬇️</button>
    <button class="ctrl-btn" onclick="send('S')" title="Кисть 1 вниз">✋⬇️</button>
    <button class="ctrl-btn" onclick="send('R')" title="Кисть 2 вниз">🤚⬇️</button>
    
    <button class="ctrl-btn stop" onclick="send('0')">🛑 СТОП ВСЁ</button>
  </div>

  <div id="platformPanel" class="controls-grid" style="display:none;">
    <button class="ctrl-btn" onclick="send('F')" title="Вперёд">⬆️</button>
    <button class="ctrl-btn" onclick="send('C')" title="Поворот вправо">🔄→</button>
    <button class="ctrl-btn" onclick="send('R')" title="Вправо">➡️</button>
    <button class="ctrl-btn" onclick="send('S')" title="Поворот влево">🔄←</button>
    
    <button class="ctrl-btn" onclick="send('B')" title="Назад">⬇️</button>
    <button class="ctrl-btn" onclick="send('L')" title="Влево">⬅️</button>
    <button class="ctrl-btn" onclick="send('0')" title="Стоп">⏹️</button>
    <button class="ctrl-btn" onclick="send('0')" title="Стоп">⏹️</button>
    
    <button class="ctrl-btn stop" onclick="send('0')">🛑 СТОП ПЛАТФОРМУ</button>
  </div>

  <div class="log-panel" id="log">
    <div class="log-entry">➡️ Готов к работе...</div>
  </div>

<script>
  let currentMode = 'manipulator';
  let currentSpeed = '1';

  // Генерация кнопок скорости
  const speeds = [
    {key:'1', val:'600'}, {key:'2', val:'900'}, {key:'3', val:'1200'},
    {key:'4', val:'1500'}, {key:'5', val:'1800'}, {key:'6', val:'2100'},
    {key:'7', val:'2400'}, {key:'8', val:'2700'}, {key:'9', val:'3000'}
  ];
  const speedPanel = document.getElementById('speedPanel');
  speeds.forEach(s => {
    const btn = document.createElement('button');
    btn.className = 'speed-btn' + (s.key===currentSpeed?' active':'');
    btn.textContent = s.key;
    btn.title = s.val + ' PWM';
    btn.onclick = () => setSpeed(s.key);
    speedPanel.appendChild(btn);
  });

  // Показать свой IP
  fetch('/ip').then(r=>r.text()).then(ip => {
    document.getElementById('ip').textContent = ip;
    log('🌐 IP: ' + ip);
  });

  function setMode(modeChar) {
    send(modeChar);
    currentMode = modeChar === 'A' ? 'manipulator' : 'platform';
    document.querySelectorAll('.mode-btn').forEach(b => b.classList.remove('active'));
    event.target.classList.add('active');
    
    document.getElementById('manipulatorPanel').style.display = 
      currentMode === 'manipulator' ? 'grid' : 'none';
    document.getElementById('platformPanel').style.display = 
      currentMode === 'platform' ? 'grid' : 'none';
    
    log('🔄 Режим: ' + (currentMode==='manipulator'?'🦾 Манипулятор':'🚗 Платформа'));
  }

  function setSpeed(key) {
    send(key);
    currentSpeed = key;
    document.querySelectorAll('.speed-btn').forEach((b,i) => {
      b.classList.toggle('active', speeds[i].key === key);
    });
    log('⚡ Скорость: ' + key);
  }

  function send(cmd) {
    fetch('/cmd?c=' + cmd)
      .then(() => log('📤 Команда: ' + cmd))
      .catch(err => log('❌ Ошибка: ' + err));
  }

  function log(msg) {
    const panel = document.getElementById('log');
    const entry = document.createElement('div');
    entry.className = 'log-entry';
    entry.textContent = new Date().toLocaleTimeString() + ' ' + msg;
    panel.prepend(entry);
    if (panel.children.length > 20) panel.removeChild(panel.lastChild);
  }

  // Поддержка клавиатуры (для ПК)
  document.addEventListener('keydown', e => {
    const key = e.key.toUpperCase();
    if ('ABFTXCSLR0123456789P'.includes(key)) {
      e.preventDefault();
      if (key === 'P') setMode('P');
      else if (key === 'A') setMode('A');
      else send(key);
    }
  });
</script>
</body>
</html>
)rawliteral";

// ========== ЛОГИКА ==========

void setup() {
  Serial.begin(115200);  // Отладка по USB
  Serial2.begin(SERIAL2_BAUD, SERIAL_8N1, SERIAL2_RX, SERIAL2_TX);
  
  // Подключение к WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("\n🔌 Подключение к "); Serial.println(ssid);
  
  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 30) {
    delay(500);
    Serial.print(".");
    timeout++; 
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi подключен!");
    Serial.print("🌐 IP адрес: "); Serial.println(WiFi.localIP());
    
    // mDNS (опционально)
    if (MDNS.begin("robot")) {
      Serial.println("🔍 mDNS: http://mnpl.local");
    }
  } else {
    Serial.println("\n❌ Не удалось подключиться к WiFi");
  }

  // Маршруты веб-сервера
  server.on("/", []() {
    server.send(200, "text/html; charset=utf-8", html_page);
  });
  
  server.on("/ip", []() {
    server.send(200, "text/plain", WiFi.localIP().toString());
  });
  
  server.on("/cmd", []() {
    if (server.hasArg("c")) {
      char cmd = server.arg("c").charAt(0);
      Serial2.write(cmd);  // Отправка на Mega2560
      
      server.send(200, "text/plain", "OK");
    } else {
      server.send(400, "text/plain", "No command");
    }
  });
  
  server.begin();
  Serial.println("🚀 Веб-сервер запущен на порту 80");
}

void loop() {
  server.handleClient();
  // MDNS.update(); // ✅ Убрано для ESP32
  
  // Прозрачная пересылка: отладка входящих от Mega2560
  while (Serial2.available()) {
    char c = Serial2.read();
    Serial.print("📥 Serial2→Debug: "); Serial.println(c);
  }
  
  delay(2);  // Стабильность
}