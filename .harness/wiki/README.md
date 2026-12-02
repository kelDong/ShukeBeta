# wiki/ —— 项目知识库

> 与 memory（过程性记录）不同，wiki 存放**当前有效**的稳定知识：协议定义、硬件资料、部署信息。

| 文件 | 内容 |
|---|---|
| mqtt-topics.md | MQTT topic 命名总表（所有节点共用，新增必须回填） |
| hardware-notes.md | 硬件资料要点（芯片/模块关键参数与坑） |
| deployment.md | 部署信息（IP、端口、账号位置约定） |

## 维护规则
- 改代码涉及 topic/协议/部署变化 → 同一次提交内更新 wiki
- wiki 与代码冲突时，先修 wiki 再改代码（wiki 是事实源）
