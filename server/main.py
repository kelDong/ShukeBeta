"""main.py —— 指挥中心入口（M1 骨架）
组成：FastAPI(8000) + MQTT 接入线程(paho) + 规则引擎占位 + 设备注册表。
启动：uvicorn main:app --host 0.0.0.0 --port 8000
"""
import json
import logging
import os
import threading
import time
from pathlib import Path

import uvicorn
from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from dotenv import load_dotenv

import db
from pusher import push

load_dotenv()

logging.basicConfig(level=logging.INFO, format="%(asctime)s %(name)s %(message)s")
log = logging.getLogger("main")

app = FastAPI(title="ShukeBeta Command Center")


@app.on_event("startup")
def _startup() -> None:
    db.init()
app.add_middleware(CORSMiddleware, allow_origins=["*"], allow_methods=["*"], allow_headers=["*"])

# 设备心跳超时判定（FR-1.6）；注册表持久化在 SQLite（db.py）
ONLINE_TIMEOUT_SEC = 120


# ---------- MQTT 接入线程 ----------
def mqtt_loop() -> None:
    import paho.mqtt.client as mqtt  # 延迟导入，Web 侧不依赖

    def on_connect(client, *_):
        client.subscribe("shukebeta/#")
        log.info("MQTT connected, subscribed shukebeta/#")

    def on_message(_client, _udata, msg):
        payload = msg.payload.decode(errors="replace")
        log.info("%s %s", msg.topic, payload)
        try:
            handle_message(msg.topic, payload)
        except Exception:
            # 单条坏消息不允许拖垮 MQTT 接入线程
            log.exception("handle_message failed: %s", msg.topic)

    client = mqtt.Client(client_id="command-center")
    client.on_connect = on_connect
    client.on_message = on_message
    host = os.getenv("MQTT_HOST", "localhost")
    port = int(os.getenv("MQTT_PORT", "1884"))
    log.info("MQTT connecting %s:%s", host, port)
    client.connect(host, port, keepalive=30)
    client.loop_forever()


def handle_message(topic: str, payload: str) -> None:
    """规则引擎占位：M1 只处理哨兵漏水与心跳；调度/联动 M4-M5 扩展。"""
    node = topic.split("/")[1] if topic.count("/") >= 2 else "?"
    db.touch_device(node)

    if topic.endswith("event/leak"):
        try:
            data = json.loads(payload) if payload.startswith("{") else {}
        except json.JSONDecodeError:
            data = {}
        point = data.get("points", "unknown")
        db.insert_alert(node, "water-leak", f"漏水点位: {point}")
        push("🚨 漏水告警", f"点位: {point}，请立即检查！（哨兵已本地蜂鸣）")
    elif topic.endswith("event/valve"):
        db.insert_alert(node, "valve-action", payload)
        push("🔒 阀门动作", payload)


# ---------- HTTP API ----------
@app.get("/api/health")
def health():
    now = time.time()
    devices = {
        node: {"online": (now - ts) < ONLINE_TIMEOUT_SEC, "last_seen_sec_ago": round(now - ts)}
        for node, ts in db.list_devices().items()
    }
    return {"status": "ok", "devices": devices}


@app.get("/api/alerts")
def alerts(limit: int = 100):
    """告警记录查询（SQLite 持久化）。"""
    return {"alerts": db.list_alerts(limit)}


@app.post("/api/push-test")
def push_test(title: str = "测试", body: str = "指挥中心推送通道测试"):
    return {"delivered": push(title, body)}


# ---------- 启动 ----------
if __name__ == "__main__":
    db.init()
    threading.Thread(target=mqtt_loop, daemon=True).start()
    uvicorn.run(app, host="0.0.0.0", port=8000)
