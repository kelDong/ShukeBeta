# skill：里程碑验收

适用：PRD 第 7 章 M0-M7 任一里程碑宣告完成前。

## 步骤

1. 从 PRD 第 3 章摘出本里程碑覆盖的全部 FR 编号
2. 逐条执行验收标准，记录实测证据（命令输出/串口日志/照片）写入 `docs/acceptance/M<n>.md`
3. 涉及 FR-1.x（安全功能）必须额外做故障注入：
   - 哨兵：拔电源 → 2 分钟内收到离线告警
   - 机器人：断 WiFi → 3 秒自动停车
   - 执行器：旁路开启 → 确认绝不误动作
4. 委派 safety-reviewer 角色（仅 FR-1.x/FR-3.x 相关时）按其清单审查
5. 审查通过后：
   - 更新 `.harness/settings.json` 对应里程碑 `status: "completed"`
   - git commit：`M<n>: <里程碑名> - <摘要>`
6. 未通过的 FR 保留 `in_progress`，缺口记入 changes/ 待办
