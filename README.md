作业放在homework2文件夹里
homework2.1完成的是作业1：
用HAL_TIM_Base_Start_IT启动计时器TIM2，用TIM2实现中断，用HAL_TIM_PeriodElapsedCallback实现如下内容：
是否按开关：previous&now pb12引脚的电位是否变化；whether_click记录之前是1否0已经按下，以判断现在是开始/结束按
消抖：noshake_time和count的差值>20ms
长短按判断：start_click_time和count的差值与1000ms（1s）比较
短按：每按一下翻转一次引脚电平
长按：用whether_blingbling记录是1否0已经在闪，以判断现在是灭掉还是开闪；每100ms翻转引脚电平（写在外面！！！因为开闪之后在下一次长按前要一直闪）
homework2.2完成的是作业2：
PSC=72-1（计算机最大频率）
TIM2：ARR=1000-1（一组波1ms）
      CRR：T=2000ms -> 1000ms实现占空比0~100% -> CRR每1ms +1/-1（微秒）
TIM3：ARR=20000-1（一组博20ms，因为舵机50Hz，1s/50Hz=20ms）
      CRR：20ms*180=3600ms实现角度0~180度（-90度~90度） CRR 500~2500（微秒） -> 角度每20ms +1/-1度
           CRR=500+20000*角度/180
homework2.3完成的是作业3：
用轮询的方式，raw存数字信号，volt存模拟信号
用HAL_ADCEx_Calibration_Start启动ADC1
用HAL_ADC_Start启动本次循环的转换，用HAL_ADC_Stop结束
用HAL_ADC_PollForCoversion等待转换
用HAL_ADC_GetValue给raw赋值
volt=raw*3.3/4095
