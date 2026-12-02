"""pusher.py —— 告警推送网关（FR-1.3）
支持 Bark（iOS）/ Server酱（微信）。失败重试 3 次，最终失败写本地日志兜底。
凭据放 server/.env（不入库）。
"""
import os
import time
import logging
from pathlib import Path

import httpx
from dotenv import load_dotenv

load_dotenv()
log = logging.getLogger("pusher")

BARK_URL = os.getenv("BARK_URL", "")          # 例: https://api.day.app/你的key
SERVERCHAN_KEY = os.getenv("SERVERCHAN_KEY", "")  # Server酱 SendKey
RETRY = 3


def push(title: str, body: str) -> bool:
    """推送到所有已配置通道；任一成功即返回 True。"""
    ok = False
    if BARK_URL:
        ok |= _send_with_retry(f"{BARK_URL}/{title}/{body}")
    if SERVERCHAN_KEY:
        ok |= _send_with_retry(
            f"https://sctapi.ftqq.com/{SERVERCHAN_KEY}.send",
            method="POST",
            data={"title": title, "desp": body},
        )
    if not ok:
        _fallback_log(title, body)
    return ok


def _send_with_retry(url: str, method: str = "GET", data: dict | None = None) -> bool:
    for attempt in range(RETRY):
        try:
            resp = (
                httpx.post(url, data=data, timeout=5)
                if method == "POST"
                else httpx.get(url, timeout=5)
            )
            if resp.status_code == 200:
                return True
        except httpx.HTTPError as e:
            log.warning("push attempt %d failed: %s", attempt + 1, e)
        time.sleep(2 * (attempt + 1))
    return False


def _fallback_log(title: str, body: str) -> None:
    """推送通道全挂时的本地兜底（FR-1.3：安全告警不允许静默丢失）。"""
    log.error("PUSH FAILED (local fallback): %s | %s", title, body)
    Path("data").mkdir(exist_ok=True)
    with open("data/push-fallback.log", "a", encoding="utf-8") as f:
        f.write(f"{time.strftime('%F %T')} {title} | {body}\n")
