"""db.py —— SQLite 持久化（M1：设备心跳 + 告警记录）
零部署，单文件 server/data/shukebeta.db；后续可平滑迁 SQLAlchemy/PostgreSQL。
"""
import sqlite3
import threading
import time
from pathlib import Path

DB_PATH = Path(__file__).parent / "data" / "shukebeta.db"
_conn: sqlite3.Connection | None = None
_lock = threading.Lock()


def init() -> None:
    global _conn
    DB_PATH.parent.mkdir(parents=True, exist_ok=True)
    _conn = sqlite3.connect(DB_PATH, check_same_thread=False)
    _conn.execute("""
        CREATE TABLE IF NOT EXISTS devices (
            node      TEXT PRIMARY KEY,
            last_seen REAL NOT NULL,
            updated_at REAL NOT NULL
        )""")
    _conn.execute("""
        CREATE TABLE IF NOT EXISTS alerts (
            id     INTEGER PRIMARY KEY AUTOINCREMENT,
            ts     REAL NOT NULL,
            node   TEXT NOT NULL,
            type   TEXT NOT NULL,
            detail TEXT NOT NULL DEFAULT ''
        )""")
    _conn.execute("CREATE INDEX IF NOT EXISTS idx_alerts_ts ON alerts(ts DESC)")
    _conn.commit()


def touch_device(node: str) -> None:
    now = time.time()
    with _lock:
        _conn.execute(
            "INSERT INTO devices(node, last_seen, updated_at) VALUES(?,?,?) "
            "ON CONFLICT(node) DO UPDATE SET last_seen=excluded.last_seen, updated_at=excluded.updated_at",
            (node, now, now),
        )
        _conn.commit()


def insert_alert(node: str, type_: str, detail: str = "") -> int:
    with _lock:
        cur = _conn.execute(
            "INSERT INTO alerts(ts, node, type, detail) VALUES(?,?,?,?)",
            (time.time(), node, type_, detail),
        )
        _conn.commit()
        return cur.lastrowid


def list_devices() -> dict[str, float]:
    with _lock:
        rows = _conn.execute("SELECT node, last_seen FROM devices").fetchall()
    return {r[0]: r[1] for r in rows}


def list_alerts(limit: int = 100) -> list[dict]:
    with _lock:
        rows = _conn.execute(
            "SELECT id, ts, node, type, detail FROM alerts ORDER BY ts DESC LIMIT ?", (limit,)
        ).fetchall()
    return [
        {"id": r[0], "ts": r[1], "time": time.strftime("%F %T", time.localtime(r[1])),
         "node": r[2], "type": r[3], "detail": r[4]}
        for r in rows
    ]
