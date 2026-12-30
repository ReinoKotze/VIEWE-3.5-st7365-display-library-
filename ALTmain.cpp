#include "INCLUDES.hpp"
////might use a STM32H743VIT6 in final board

extern "C" {

volatile uint32_t lcd_last_refresh_ms;

void setup()
{
    Interrupts_StartTimers();
    LCD_Init();
    lv_init();
    lv_tick_set_cb(HAL_GetTick);
    lv_port_disp_init();
    ui_init();
}

void tasks() ///aka void loop 
{
    LV_TIM_UPDATE(); /// non blocking Tearing effect input use
    NON_BLOCKING_VSYNC();
///////////////////////////
}


void NON_BLOCKING_VSYNC()
{

    static uint32_t last_refresh_ms;
    if(lv_port_disp_busy()) return;
    bool te_due = lv_port_disp_service();
    uint32_t now = HAL_GetTick();
    /* Restore the simple TE-driven loop, with a 33 ms missing-TE fallback. */
    if(te_due || (uint32_t)(now - last_refresh_ms) >= 33U) {
        uint32_t before = HAL_GetTick();
        lv_display_refr_timer(NULL);
        last_refresh_ms = HAL_GetTick();
        lcd_last_refresh_ms = last_refresh_ms - before;
        /* Wait for a fresh edge on the next iteration, without blocking. */
        (void)lv_port_disp_service();
    }
}

void LV_TIM_UPDATE()
{
    static uint32_t last_timer_ms;
    uint32_t mask = __get_PRIMASK();
    __disable_irq();
    uint8_t due = lvgl_timer_due;
    lvgl_timer_due = 0U;
    __set_PRIMASK(mask);
    uint32_t now = HAL_GetTick();
    if(due || (uint32_t)(now - last_timer_ms) >= 5U) {
        last_timer_ms = now;
        lv_timer_handler();
    }
}

}
