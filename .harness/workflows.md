# 会话工作流

> 本目录存放可复用的任务流程说明，供 harness 会话按需加载。

## 常用工作流

### start-session.md 式的开工流程（每次会话开始时）

1. 读 `.harness/instructions.md` 与 `.harness/settings.json`，确认当前里程碑状态
2. 用 `todo_write` 把当前里程碑拆为待办
3. 涉及安全需求（FR-1.x）时先重读 PRD 对应验收标准

### 里程碑完成流程

1. 对照 PRD 验收标准逐条实测，把证据（命令输出/日志摘要）写入 `docs/acceptance/M<n>.md`
2. 更新 `.harness/settings.json` 中对应里程碑 `status: "completed"`
3. git commit：`M<n>: <里程碑名> - <摘要>`

### 新增传感器接入流程

1. 在 PRD 确认归属 FR 编号；无归属则先补 PRD
2. 固件侧：`pins.h` 加引脚 → 驱动模块化（`sensors_xxx.cpp/h`）→ 采样防抖
3. 服务端侧：MQTT topic 命名 `shukebeta/<node>/<sensor>/event` → 规则引擎加判断 → 告警推送模板
4. 看板侧：点位卡片展示
