#include "board_init.h"
#include "fsl_gpio.h"

static inline void simple_delay(uint32_t ticks) {
  uint32_t iters_per_ticks = SystemCoreClock / 5000U;
  if (iters_per_ticks == 0U) {
    iters_per_ticks = 1U;
  }

  while (ticks--) {
    for (volatile uint32_t i = 0; i < iters_per_ticks; ++i) {
      __NOP();
    }
  }
}

int main(void) {
  BOARD_InitHardware();

  for (;;) {
    // 核心板蓝色LED
    GPIO_PinWrite(GPIO1, 9, 0);
    simple_delay(500);
    GPIO_PinWrite(GPIO1, 9, 1);
    simple_delay(500);
  }
}
