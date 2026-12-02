# 部署信息

> 敏感凭据（WiFi 密码、推送 token）不写入本仓库——只记录"放在哪、叫什么名"，实际值放本地 .env / secrets.h（已 gitignore）。

## 网络

| 项 | 值 | 备注 |
|---|---|---|
| 家庭/现场 WiFi SSID | 本地 secrets.h / server/.env | 固件侧用 `secrets.h`（模板：secrets.h.example） |
| 指挥中心静态 IP | 192.168.1.100（计划值） | 路由器 DHCP 绑定 MAC |
| MQTT Broker | mosquitto @ 192.168.1.100:1883 | 局域网内无鉴权起步，远程化阶段（M7）再加密鉴权 |
| 服务端 API | http://192.168.1.100:8000 | FastAPI/uvicorn |
| 看板网页 | http://192.168.1.100:8080 | 静态托管 web/ |
| 推送通道 | Bark（iOS）/ 微信推送（Server酱） | token 存 server/.env |

## 端口清单

| 端口 | 服务 |
|---|---|
| 1883 | MQTT |
| 8000 | FastAPI |
| 8080 | 看板静态页 |
| 80 | ESP32-CAM 视频流（各设备自带） |

## 运行

```bash
# 服务端
cd server && pip install -r requirements.txt
uvicorn main:app --host 0.0.0.0 --port 8000

# MQTT（Windows 需先安装 mosquitto）
mosquitto -c mosquitto.conf

# 看板
cd web && python -m http.server 8080
```

## 凭据存放约定

- `firmware/*/secrets.h`：WiFi SSID/密码（模板 secrets.h.example 入库，真文件不入库）
- `server/.env`：推送 token、Broker 地址
- 两者均已列入 .gitignore 精神（需补充具体条目：secrets.h、.env）
