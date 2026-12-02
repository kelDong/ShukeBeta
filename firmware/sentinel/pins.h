// pins.h —— 哨兵（ESP32 DevKit V1）引脚分配
// 对应 PRD FR-1.x；修改引脚必须同步更新 docs/接线图
#pragma once

// 漏水传感器 ×3（DO 数字输出）
#define PIN_LEAK_KITCHEN   32
#define PIN_LEAK_WASHER    33
#define PIN_LEAK_BATHROOM  25

// 有源蜂鸣器
#define PIN_BUZZER         26

// 继电器 → 电动球阀（高电平吸合）
#define PIN_VALVE_RELAY    27

// 物理旁路开关（低电平有效）
#define PIN_BYPASS_SWITCH  14

// 人体红外 HC-SR501（安防扩展 FR-6.1）
#define PIN_PIR            35

// 电流互感器采样（安防扩展 FR-6.2，模拟口）
#define PIN_CURRENT_CT     34

// MQTT
#define MQTT_HOST          "192.168.1.100"   // 指挥中心地址
#define TOPIC_BASE         "shukebeta/sentinel"
