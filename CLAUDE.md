# CLAUDE.md — STM32F407 天空星开发板项目

## 当前项目
- **芯片**: STM32F407VGT6 (Cortex-M4F, 168MHz, 1024KB Flash)
- **开发板**: 立创·天空星 STM32F407VGT6 高配版 (PRO)
- **工作目录**: `hellof407vgt/` (STM32CubeMX 生成)
- **HAL 库**: STM32Cube FW_F4 V1.27.1

## 快速连接
- **LED**: PB2 (高电平点亮)
- **串口**: PA9(TX), PA10(RX), 115200
- **SWD**: PA13(SWDIO), PA14(SWCLK), PB3(SWO)
- **按键**: PA0(WKUP), BOOT0(DFU), NRST(复位)

## 回答规则
1. 讨论引脚配置时必须查 `memory/skystar-f407-board.md`
2. 所有代码针对 STM32F407VGT6 + HAL 库
3. 用户是初学者，以教学方式回答
4. PA13/PA14 绝对不能改成 GPIO
