// pins.h —— 小车底盘（ESP32 DevKit V1 + TB6612）引脚分配
// 对应 PRD FR-3.x
#pragma once

// TB6612：左电机 PWMA/AIN1/AIN2，右电机 PWMB/BIN1/BIN2
#define PIN_PWMA           25   // 左电机调速 (PWM)
#define PIN_AIN1           26
#define PIN_AIN2           27
#define PIN_PWMB           32   // 右电机调速 (PWM)
#define PIN_BIN1           33
#define PIN_BIN2           14

// TB6612 STBY
#define PIN_STBY           13

// HC-SR04 超声波
#define PIN_TRIG           12
#define PIN_ECHO           35   // 输入-only 引脚

// TCRT5000 五路循迹（数字输出）
#define PIN_LINE_1         39
#define PIN_LINE_2         34
#define PIN_LINE_3         4
#define PIN_LINE_4         16
#define PIN_LINE_5         17

// DHT22
#define PIN_DHT            18

// PWM 参数
#define PWM_FREQ           1000
#define PWM_RES            8    // 0-255

// 失联保护（FR-3.7）
#define LINK_LOST_STOP_MS  3000

#define MQTT_HOST          "192.168.1.100"
#define TOPIC_BASE         "shukebeta/robot"
