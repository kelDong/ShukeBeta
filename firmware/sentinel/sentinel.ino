// sentinel.ino —— 防漏水哨兵固件（M1 主循环骨架）
// 覆盖 PRD：FR-1.1 漏水检测 / FR-1.2 本地告警 / FR-1.3 MQTT 上报 /
//          FR-1.4 自动关阀(5s确认) / FR-1.5 物理旁路 / FR-1.6 心跳
// 设计原则：全部非阻塞 millis() 状态机；安全动作不依赖服务端在线。
// 板型：ESP32 DevKit V1；编译目标 esp32:esp32:esp32

#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"
#include "pins.h"

WiFiClient   net;
PubSubClient mqtt(net);

// ---------- 时间常量（ms） ----------
const uint32_t LEAK_DEBOUNCE_MS   = 3000;   // FR-1.1 连续导通 3s 判漏水
const uint32_t VALVE_CONFIRM_MS   = 5000;   // FR-1.4 关阀前确认延时
const uint32_t HEARTBEAT_MS       = 60000;  // FR-1.6 心跳周期
const uint32_t SENSOR_POWER_MS    = 50;     // 间歇供电采样窗（防电腐蚀）
const uint32_t SENSOR_CYCLE_MS    = 1000;   // 采样周期
const uint32_t MQTT_RETRY_MS      = 5000;

// ---------- 状态机 ----------
enum LeakState { IDLE, WET_CONFIRMING, ALARM, VALVE_PENDING };
LeakState leakState = IDLE;
uint32_t  wetSince = 0, confirmSince = 0, lastSample = 0, lastBeat = 0, lastMqttTry = 0;
bool      valveClosed = false;
bool      alarmLocal  = false;          // 蜂鸣器驱动位

bool anyLeakRaw() {
  // DO 低电平触发（多数 LM393 模块如此；到货实测后如相反改这里）
  return digitalRead(PIN_LEAK_KITCHEN) == LOW
      || digitalRead(PIN_LEAK_WASHER)  == LOW
      || digitalRead(PIN_LEAK_BATHROOM)== LOW;
}

bool bypassOn() {  // 物理旁路开关：低电平=旁路有效
  return digitalRead(PIN_BYPASS_SWITCH) == LOW;
}

void valveSet(bool close) {          // FR-1.4 / FR-1.7
  digitalWrite(PIN_VALVE_RELAY, close ? HIGH : LOW);
  valveClosed = close;
}

void publish(const char* sub, const char* payload, bool retain = false) {
  String t = String(TOPIC_BASE) + "/" + sub;
  mqtt.publish(t.c_str(), payload, retain);
}

void connectNet() {                  // 断线自动重连（非阻塞轮询）
  if (WiFi.status() == WL_CONNECTED && mqtt.connected()) return;
  uint32_t now = millis();
  if (now - lastMqttTry < MQTT_RETRY_MS) return;
  lastMqttTry = now;
  if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) {
    mqtt.connect("sentinel");
    if (mqtt.connected()) {
      mqtt.subscribe((String(TOPIC_BASE) + "/cmd/#").c_str());
      publish("state/online", "1", true);   // retained：上线即登记
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LEAK_KITCHEN, INPUT_PULLUP);
  pinMode(PIN_LEAK_WASHER,  INPUT_PULLUP);
  pinMode(PIN_LEAK_BATHROOM,INPUT_PULLUP);
  pinMode(PIN_PIR,          INPUT);
  pinMode(PIN_BYPASS_SWITCH,INPUT_PULLUP);
  pinMode(PIN_BUZZER,      OUTPUT);
  pinMode(PIN_VALVE_RELAY, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  valveSet(false);                    // 上电默认开阀

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  // TODO(M1): mqtt.setCallback 处理 cmd/valve 远程开关阀（带 confirmToken 校验）
}

void loop() {
  mqtt.loop();
  connectNet();
  uint32_t now = millis();

  // ---- 心跳（FR-1.6）----
  if (now - lastBeat >= HEARTBEAT_MS) {
    lastBeat = now;
    char buf[96];
    snprintf(buf, sizeof(buf),
      "{\"ts\":%lu,\"bypass\":%d,\"valve\":\"%s\"}",
      now, bypassOn() ? 1 : 0, valveClosed ? "closed" : "open");
    publish("state/heartbeat", buf);
  }

  // ---- 漏水采样状态机（FR-1.1/1.2/1.4/1.5）----
  if (now - lastSample >= SENSOR_CYCLE_MS) {
    lastSample = now;
    bool wet = anyLeakRaw();

    switch (leakState) {
      case IDLE:
        if (wet) { wetSince = now; leakState = WET_CONFIRMING; }
        break;

      case WET_CONFIRMING:                    // 3 秒持续判定
        if (!wet) { leakState = IDLE; }
        else if (now - wetSince >= LEAK_DEBOUNCE_MS) {
          leakState = ALARM;
          alarmLocal = true;                  // 本地蜂鸣（不依赖网络）
          digitalWrite(PIN_BUZZER, HIGH);
          publish("event/leak",
            "{\"points\":\"kitchen|washer|bathroom\",\"ts\":..}");
        }
        break;

      case ALARM:
        // 自动关阀：旁路无效时，确认 5s 后执行（FR-1.4/1.5）
        if (!bypassOn() && !valveClosed) {
          if (leakState == ALARM && confirmSince == 0) confirmSince = now;
          if (now - confirmSince >= VALVE_CONFIRM_MS) {
            valveSet(true);
            publish("event/valve", "{\"action\":\"auto-close\",\"ts\":..}");
            confirmSince = 0;
          }
        }
        // TODO(M1): 漏水解除（连续 60s 干燥）→ 停蜂鸣 + 推送复位（关阀仍需人工确认）
        break;

      case VALVE_PENDING: break;              // 预留：关阀执行中
    }
  }

  // TODO(M1): 传感器间歇供电（GPIO 供电脚控制，每 1s 上电 50ms 采样）
  // TODO(M1): PIR 布防时段判断 + event/pir 上报（FR-6.1）
}
