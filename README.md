# 舒克贝塔 · 移动监控巡检平台

ESP32 低成本"固定哨兵 + 移动巡检机器人 + 统一指挥中心"监控巡检平台。
支持厂房/景区场景剧本，远期扩展空中无人机节点（舒克）。

## 文档

| 文档 | 说明 |
|---|---|
| [PRD-舒克贝塔移动监控巡检平台.md](PRD-舒克贝塔移动监控巡检平台.md) | 需求文档（功能/非功能/验收标准/BOM） |
| [项目计划.md](项目计划.md) | 实施排期与操作步骤 |
| [系统架构图.html](系统架构图.html) | 总体架构交互式可视化 |
| [docs/architecture.md](docs/architecture.md) | 架构说明文档（文字版） |
| [.harness/instructions.md](.harness/instructions.md) | Agent 会话行为准则 |

## 目录结构

```
├── firmware/
│   ├── sentinel/   哨兵固件：漏水检测/蜂鸣/继电器/电动阀
│   ├── cam/        摄像头固件：视频流/移动侦测抓拍
│   └── chassis/    小车固件：遥控/避障/循迹
├── server/         服务端：MQTT 接入、告警推送、调度、规则引擎
│   └── config/     场景剧本（厂房模式/景区模式）
├── web/            指挥中心网页
├── docs/           接线图、验收记录
└── .harness/       Agent 会话配置（instructions/settings/workflows）
```

## 系统节点

| 节点 | 代号 | 硬件 | 状态 |
|---|---|---|---|
| 指挥中心 | — | 电脑服务端 | 规划中 |
| 固定哨兵 | 🏠 | ESP32 DevKit V1 + 漏水/烟雾传感器 + 电动阀 | M1 |
| 监控节点 | 📷 | ESP32-CAM (OV2640) | M2 |
| 地面机器人 | 🚗 贝塔 | DevKit V1 + 底盘 + TB6612 | M3-M4 |
| 空中节点 | ✈️ 舒克 | ArduPilot 无人机 | 远期 |

## 快速开始（硬件到货前）

```bash
# 服务端
cd server
pip install -r requirements.txt
python main.py

# 网页
cd web && python -m http.server 8080
```

## 安全声明

本系统包含执行器自动处置（电动阀/继电器）功能：
- 强电（220V）施工必须断电作业，机械安装建议外包专业人员
- 所有自动处置均有物理旁路开关与二次确认
- 安全系统带心跳监测，不允许静默失效
