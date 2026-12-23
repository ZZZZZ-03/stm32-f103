# stm32-f103

STM32F103C8T6（标准库）实验仓。除 05 外，OLED 驱动与字库沿用课程库。

## 实验

| 实验 | 内容 |
|---|---|
| 01-led-blink | GPIO 输出 + SysTick 延时 |
| 02-key-led | 按键输入 + 轮询消抖（两态状态机） |
| 03-tim2-led | TIM2 更新中断 + NVIC |
| 04-ir-polling | 对射式红外传感器轮询读取 |
| 05-oled-mylib | SSD1306 软件模拟 I2C 驱动（精简版，无字库） |
| 06-ir-exti-nvic | 双 EXTI：NVIC 抢占 / 同级排队 / 长 ISR 饿死 / 挂起位重触发实验，含 SysTick 毫秒时基 |
| 07-rotary-encoder | 正交编码器解码：A 相 EXTI 中断 + B 相电平判向，20ms 时间戳消抖，ISR 记账 / 主循环报账 |
| 08-pwm-breathing-led | 软件 PWM 呼吸灯：SysTick 毫秒时基 + 20ms 周期占空比三角波，渐亮渐灭 |
| 09-knob-breathing-led | 三件小系统：旋转编码器调速（20ms 时间戳消抖 EXTI）+ 软件 PWM 呼吸灯 + OLED 数值显示 |
| 10-hardware-pwm-breathing-led | TIM2 硬件 PWM 呼吸灯：PWM1 输出比较 + AF_PP 复用输出 + 编码器调速 + OLED 显示，SysTick 时基收进 Delay_Init() |
| 11-hardware-pwm-servo | TIM2 硬件 PWM 驱动舵机：50Hz 周期（Period 19999），CCR 500~2500 对应 0~180°，锯齿扫描 + 编码器调速 + OLED 显示 |
| 12-hardware-pwm-dc-motor | TIM2 硬件 PWM 驱动直流电机（TB6612）：20kHz（PSC 0 / Period 3599），CCR = speed 绝对值 × 36 对应 ±100 挡，AIN1/AIN2 定方向，编码器调速 + OLED 显示；已知问题：电机碳刷噪声串入编码器 A 线致数值自爬（待电机两端加 104 电容） |
| 13-encoder-interface | TIM3 编码器接口模式（TI12）：PA6/PA7 双通道输入捕获 + 编码器接口硬件解码，OLED 显示计数与 A/B 电平；教训：编码器模式下 PSC 必须 1-1（PSC=71 时脉冲被预分频吞掉，约 18 格才 ±1），TIM_Cmd 放在配置之后（否则上电有空转窗口）；修正版已上板复核，一格 ±4 |
| 14-adc-dma-multi-channel | ADC 三通道（PA1/PA2/PA3）扫描 + DMA1 通道 1 循环搬入数组，OLED 每行显示原始值与换算电压；非连续模式，每次读取启动一轮并等 DMA 传输完成旗（TC1）；采样时间 239.5 周期 |
| 15-ld2410c-frame-sync | LD2410C 人体感应雷达串口帧同步：中断里找帧头/收满/认帧尾，OLED 显示状态与距离 |
