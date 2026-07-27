# BNO086_SlimeTK

从零开发的 **BNO086 + nRF52840 SlimeVR 追踪器**项目。

> [!IMPORTANT]
> 最终硬件必须使用 **BNO086 + nRF52840**。BNO085 仅用于参考 BNO08x 系列协议；ESP32 仅保留为历史基线和可选对照平台，不是最终产品主控。

## 项目目标

本仓库记录从官方 SlimeVR DIY 流程出发，完成以下工作的过程：

- 审计 SlimeVR Tracker ESP 中已有的 BNO08x 实现，作为协议参考。
- 以官方 SlimeNRF Tracker/Receiver 和 Zephyr 为最终固件基础。
- 为 SlimeNRF 新增 BNO086 SHTP/SH-2 驱动及诊断能力。
- 建立 USB 供电的 nRF52840 + BNO086 最小验证平台。
- 完成 nRF Tracker、ESB Receiver、主机日志工具和稳定性测试。
- 在验证完成后设计正式追踪器 PCB、电源系统、外壳和装配流程。

## 当前状态

项目处于早期工程验证阶段。已完成：

- 锁定 SlimeVR Tracker ESP 上游基线提交。
- 审计 BNO08x 驱动、传感器抽象层和依赖关系。
- 建立 SH-2/SHTP 协议资料索引与驱动映射。
- 建立首轮 BNO086 实验器材采购与来料验收清单。
- 建立独立固件开发工作区，并完成 ESP32-WROOM-32 可复现基线编译。
- 建立 23 项硬件无关的 SHTP/SH-2 协议测试。
- 确定最终主控强制改为 nRF52840；后续主线切换至 SlimeNRF/Zephyr。
- 完成 SlimeNRF Tracker 的 `promicro_uf2/nrf52840/i2c` 无修改基线编译。
- 完成 nRF52840 Dongle Receiver 基线编译，并记录 NCS v3.3.0 USB 栈兼容性覆盖项。
- 建立首批可移植 C 语言 BNO086 协议代码与主机测试。

尚未完成真实 BNO086 硬件兼容性验证，因此本仓库目前**不是可直接量产的成品方案**。

## 仓库结构

```text
BNO086_SlimeTK/
├── 01_Firmware_Source/          # 上游固件基线和版本记录
├── 02_BNO086_Driver_Audit/      # 现有驱动路径与兼容性审计
├── 03_Protocol_Documents/       # 协议来源索引及项目分析
├── 04_Hardware_Procurement/     # 首轮实验器材与来料验收
├── 05_Firmware_Development/     # ESP32 历史基线与对照记录
├── 06_Protocol_Tests/           # 硬件无关 SHTP/SH-2 测试
├── 07_nRF52840_Migration/       # SlimeNRF/Zephyr 迁移计划与开发记录
├── 08_nRF_Firmware_Source/      # 锁定的官方 Tracker/Receiver 上游源码
├── 09_nRF_Firmware_Development/ # 隔离的 Zephyr/NCS 开发与构建记录
├── 10_BNO086_Driver_Development/ # BNO086 C 协议层、架构与驱动开发
└── 知识库/                       # 官方资料摘要、案例和实施路线
```

`00_Project_Context/` 是本地工作上下文，不属于公开仓库。

## 获取历史 ESP 固件基线

SlimeVR Tracker ESP 以 Git submodule 方式固定在提交：

`5e680f7cb0912a2de28574fba3530c4bcd99a959`

克隆时使用：

```bash
git clone --recurse-submodules https://github.com/Bys617120/BNO086_SlimeTK.git
```

已有克隆可运行：

```bash
git submodule update --init --recursive
```

## 文档分发说明

CEVA/Hillcrest 的 BNO08x、SH-2 和 SHTP PDF 及其全文提取仅用于本地研究，未包含在公开仓库中。`03_Protocol_Documents/SOURCE_INDEX.md` 提供原始发布地址、版本和用途，请从权利人或可信来源自行下载。

## 安全提示

- 首轮验证仅使用 USB/受控 3.3 V 电源，不接入锂电池充电系统。
- 不把 BNO085 当作 BNO086 替代品。
- 不把 ESP32/Wi-Fi 设计当作最终 nRF52840/ESB 产品方案。
- 未完成电池保护、充电电流、负载共享和温升审查前，不制造可穿戴电池版本。
- 本项目按实验性硬件和软件提供，不承担适销性或特定用途保证。

## 许可证与引用

- 本仓库原创内容采用 [MIT License](LICENSE)。
- 第三方项目、文档和许可证见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。
- 学术或项目引用信息见 [CITATION.cff](CITATION.cff)。

SlimeVR、BNO086、CEVA、SparkFun 等名称和商标归各自权利人所有。本项目与这些权利人不存在官方隶属关系，除非来源页面另有明确说明。
