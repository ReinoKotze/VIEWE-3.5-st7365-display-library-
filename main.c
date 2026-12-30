
void setup();
void tasks();
uint32_t non_blocking_task(uint32_t last_tick, const uint32_t delay_interval) ;

int main(void)
{
  MPU_Config():

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
	
  setup();

  while (1)
  {
	  tasks();
  }
}

