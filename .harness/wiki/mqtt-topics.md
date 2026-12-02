# MQTT Topic 总表

Broker：指挥中心上的 Mosquitto（地址见 deployment.md）

命名规范：`shukebeta/<node>/<source>/<type>`
- `<node>`：sentinel / robot / cam / drone(远期)
- `<type>`：event（事件，一次性）/ state（状态，周期上报）/ cmd（下行命令）

## 哨兵 sentinel

| Topic | 方向 | 载荷 | 说明 |
|---|---|---|---|
| `shukebeta/sentinel/state/heartbeat` | 上行 | `{"ts":..,"bypass":0/1,"valve":"open/closed"}` | 60s 周期 |
| `shukebeta/sentinel/event/leak` | 上行 | `{"point":"kitchen/washer/bathroom","ts":..}` | 漏水触发（3s 防抖后） |
| `shukebeta/sentinel/event/smoke` | 上行 | `{"value":..}` | MQ-2 触发 |
| `shukebeta/sentinel/state/env` | 上行 | `{"temp":..,"humi":..}` | DHT22，5min 周期 |
| `shukebeta/sentinel/cmd/valve` | 下行 | `{"action":"open/close","confirmToken":".."}` | 需二次确认 token |
| `shukebeta/sentinel/cmd/bypass` | 下行 | `{"action":"enable/disable"}` | 旁路查询/镜像（物理开关为准） |

## 机器人 robot

| Topic | 方向 | 载荷 | 说明 |
|---|---|---|---|
| `shukebeta/robot/state/heartbeat` | 上行 | `{"ts":..,"mode":"manual/patrol/search","batt":..}` | 60s |
| `shukebeta/robot/event/checkpoint` | 上行 | `{"id":..,"name":..,"photo":..,"dht":{..}}` | 打卡上报 |
| `shukebeta/robot/event/target` | 上行 | `{"found":true,"photo":..}` | 搜索发现目标 |
| `shukebeta/robot/cmd/mode` | 下行 | `{"mode":"manual/patrol/search"}` | 模式切换 |
| `shukebeta/robot/cmd/dispatch` | 下行 | `{"point":1}` | 告警联动派单（去某点位） |

## 摄像头 cam

| Topic | 方向 | 载荷 | 说明 |
|---|---|---|---|
| `shukebeta/cam/state/heartbeat` | 上行 | `{"ts":..}` | 60s |
| `shukebeta/cam/event/motion` | 上行 | `{"photo":"<url>"}` | 移动侦测抓拍 |
| `shukebeta/cam/cmd/snapshot` | 下行 | `{}` | 立即抓拍，照片 URL 经 event 返回 |

## 规则
- 新增 topic：先改本表，再写代码（wiki 是事实源）
- cmd 类载荷必须含 `confirmToken`（执行器类）或 3s 失效时间戳
