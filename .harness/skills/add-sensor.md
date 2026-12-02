# skill：接入新传感器

适用：任何新传感器类型加入哨兵/小车。前置：确认归属 PRD FR 编号，无归属先补 PRD。

## 步骤

### 1. 固件（对应板块 firmware/*）
1. `pins.h` 分配引脚（避开 GPIO 0/2/15；输入-only 引脚只接输出型传感器）
2. 新建 `sensors_<name>.cpp/h`：init() / read() / 独立采样周期
3. 防抖：数字量连续 3 秒一致才算有效状态；模拟量滑动平均
4. MQTT 发布：`shukebeta/<node>/<sensor>/event`，JSON：`{"state":..,"ts":..}`
5. 若为执行器类：必须走继电器三要素（二次确认/防抖/旁路），禁止直接驱动

### 2. 服务端
1. `server/config/` 对应场景剧本加传感点位与告警规则
2. 规则引擎注册 topic 订阅与条件判断
3. 推送模板：事件名/点位/照片链接
4. 写"注入测试"：如何人为触发（倒水/打火机烟雾/遮挡 PIR）

### 3. 看板
1. 点位卡片：状态徽标 + 最近触发时间
2. 告警中心联动

### 4. 收尾
- 更新 wiki/mqtt-topics.md
- docs/acceptance/ 补验收证据
- git commit：`<module>: add <sensor>（FR-x.x）`
