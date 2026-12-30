


volatile uint8_t TEFLAG;



static constexpr uint32_t LCD_TE_MIN_PERIOD_MS = 12U;








static void disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *pixels)
{
if(!updates_enabled) {
        lv_display_flush_ready(disp);
        return;
    }
    if(pixels == NULL || area->x1 < 0 || area->y1 < 0 ||
      area->x2 >= static_cast<int32_t>(MY_DISP_HOR_RES) ||
      area->y2 >= static_cast<int32_t>(MY_DISP_VER_RES)) {
        Error_Handler();
        return;
    }
    uint32_t width = (uint32_t)(area->x2 - area->x1 + 1);
    uint32_t rows = (uint32_t)(area->y2 - area->y1 + 1);
    uint32_t stride = lv_display_get_buf_active(disp)->header.stride;
    if(stride < width * 2U || (stride & 1U) != 0U ||
       rows > LVGL_DRAW_BUFFER_SIZE / stride) {
        Error_Handler();
        return;
    }
    if(flushing_display != NULL) {
        Error_Handler();
        return;
    }
    /* PARTIAL mode redraws each buffer before reuse. Compact padded rows in
       place so MDMA can stream the exact rectangle without padding pixels. */
    uint32_t row_bytes = width * 2U;
    if(stride != row_bytes) {
        for(uint32_t y = 1; y < rows; ++y)
            memmove(pixels + y * row_bytes, pixels + y * stride, row_bytes);
    }
    flushing_display = disp;
		
	 if(LCD_StartBitmapMDMA_IT(static_cast<uint16_t>(area->x1),
                             static_cast<uint16_t>(area->y1),
                             static_cast<uint16_t>(area->x2),
                             static_cast<uint16_t>(area->y2),
                             reinterpret_cast<const uint16_t *>(pixels)) != HAL_OK) {
        flushing_display = NULL;
        Error_Handler();
    }
}



bool lv_port_disp_busy(void) { return flushing_display != NULL; }

void lv_port_disp_mdma_complete_isr(bool success)
{


    lv_display_t *disp = flushing_display;
    if(disp != NULL) {
        lv_display_flush_ready(disp);
        flushing_display = NULL;
    }
}
void lv_port_disp_init(void)
{
	memset(draw1, 0, LVGL_DRAW_BUFFER_SIZE);
	memset(draw2, 0, LVGL_DRAW_BUFFER_SIZE);

    lv_display_t *disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers(disp, draw1, draw2, LVGL_DRAW_BUFFER_SIZE,LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, disp_flush);
    lv_display_delete_refr_timer(disp);
    lv_display_set_default(disp);
}

void disp_enable_update(void) { updates_enabled = true; }
void disp_disable_update(void) { updates_enabled = false; }

/* PD3 TE publishes one coalesced event; it never renders or waits. */
void lv_port_disp_te_isr(void)
{
    uint32_t now = HAL_GetTick();

    if(te_time_valid)
    {
        uint32_t elapsed_ms = now - last_te_ms;
        if(elapsed_ms < LCD_TE_MIN_PERIOD_MS)
        {
            return;
        }
        lcd_te_period_ms = elapsed_ms;
    }

    last_te_ms = now;
    te_time_valid = true;
    refresh_pending = 1U;
    TEFLAG = 1U;
}

bool lv_port_disp_service(void)
{
    uint32_t mask = __get_PRIMASK();
    __disable_irq();
    bool pending = refresh_pending != 0U;
    refresh_pending = 0U;
    __set_PRIMASK(mask);
    return pending;
}
