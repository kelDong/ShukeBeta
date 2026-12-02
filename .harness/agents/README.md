# agents/ —— 角色定义

本目录存放项目中可委派 Agent 的角色定义（system prompt 片段）。
委派子任务时，将对应角色文件内容作为子 Agent 的指令前缀，并附上 `.harness/instructions.md`。

## 文件格式

```markdown
# 角色：<名称>
## 职责
## 输出要求
## 禁止事项
```

## 现有角色

| 文件 | 角色 | 典型委派任务 |
|---|---|---|
| firmware-dev.md | 固件工程师 | Arduino/ESP32 代码编写、引脚方案 |
| server-dev.md | 服务端工程师 | MQTT 接入、规则引擎、推送服务 |
| safety-reviewer.md | 安全审查员 | FR-1.x 安全需求审查、验收证据核查 |
