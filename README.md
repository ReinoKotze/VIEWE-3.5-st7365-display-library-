# VIEWE-3.5-st7365-display-library-

I am using a few special functions so I don't have any blocking delays in display rendering. Also i an using FMC and DMA to write to the display. I was able to get 59fps lvgl displayed refresh rate and 0% cpu usage (also on the lvgl metrics display). The display part number is UEED035HV-RX40. 


TEARING EFFECT 

For the tearing effect I am using a non blocking tearing effect function "void lv_port_disp_te_isr(void)" in file LVGL_LCD_LINK.cpp and "void NON_BLOCKING_VSYNC()" in ALTmain.cpp". This just sets an TE flag to 1 in the LVGL_LCD_LINK based on input on the TE pin and it greatly reduces cpu usage. Then when an refresh and TE is due it will run the LV_port_disp_service to write to the this display. There are a few fail safes that's needed if you are playing around with jumper wires built into the NON_BLOCKING_VSYNC function that will force a refresh even if TE had not been due for an set time. The NON_BLOCKING_VSYNC() is run in the main loop. 

LV_TIM_UPDATE

Normally you run this in your main loop with lets say an hal delay of 5ms, but this was causing high cpu usage. So this function just checks if 5ms has elapesd and if so will run lv_timer_handler. 

ALTmain

I want to use C++ tools so I have a separate alternate main that's C++ that links into the C main. This enables me to write my libraries and files in C++ and still have the convent ability to use STM32cube mx. 

Fill(BLACK) in LCD_Init()

In my init function for this display in file st7365_3.5inch.cpp I have a fill display function. you would want to do this before turning the display on, otherwise it will just show static for s split second. I found this very annoying to I added this. 

pins to microcontroller (stm32h743iit) running fmc at 112MHz 

<img width="268" height="182" alt="image" src="https://github.com/user-attachments/assets/74d9ee69-3e22-4e39-9c1b-f0fee8ab4022" />
<img width="617" height="296" alt="image" src="https://github.com/user-attachments/assets/4fa7376b-3646-4891-8fad-611f3fbdf917" />

LCD_PIN=Controller_Pin


TE     =PD3

CS/NE1 =PC7

WR/NWE =PD5

RS/A0  =PF0

RD/NOE =PD4

RESET  =PD2

FMC_D0=PD14

FMC_D1=PD15	

FMC_D2=PD0	

FMC_D3=PD1	

FMC_D4=PE7	

FMC_D5=PE8	

FMC_D6=PE9	

FMC_D7=PE10	

FMC_D8=PE11	

FMC_D9=PE12	

FMC_D10=PE13	

FMC_D11=PE14	

FMC_D12=PE15	

FMC_D13=PD8	

FMC_D14=PD9	

FMC_D15=PD10	

