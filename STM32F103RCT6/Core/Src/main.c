#include "stm32f1xx.h"

/* STM32F103RCT6 - blink onboard LED (PC13) */
static volatile uint32_t tick = 0;

void SysTick_Handler(void)
{
  tick++;
}

static void delay_ms(uint32_t ms)
{
  uint32_t start = tick;
  while ((tick - start) < ms) { }
}

/* Set system clock to 72MHz from 8MHz HSE, PLL x9 */
static void SystemClock_72MHz(void)
{
  uint32_t tmp;

  /* Enable HSE */
  RCC->CR |= RCC_CR_HSEON;
  while (!(RCC->CR & RCC_CR_HSERDY)) { }

  /* Flash: 2 wait states + prefetch */
  FLASH->ACR = FLASH_ACR_LATENCY_2 | FLASH_ACR_PRFTBE;

  /* AHB=72M, APB1=36M, APB2=72M */
  RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);
  RCC->CFGR |= RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1;

  /* PLL source = HSE, x9 */
  tmp = RCC->CFGR & ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL);
  RCC->CFGR = tmp | RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9;

  RCC->CR |= RCC_CR_PLLON;
  while (!(RCC->CR & RCC_CR_PLLRDY)) { }

  /* Switch to PLL */
  RCC->CFGR &= ~RCC_CFGR_SW;
  RCC->CFGR |= RCC_CFGR_SW_PLL;
  while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) { }

  SystemCoreClock = 72000000U;
}

int main(void)
{
  SystemClock_72MHz();

  /* SysTick: 1kHz */
  SysTick_Config(SystemCoreClock / 1000U);

  /* Enable GPIOC clock */
  RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

  /* PC13 push-pull output, 2MHz */
  GPIOC->CRH &= ~(GPIO_CRH_MODE13 | GPIO_CRH_CNF13);
  GPIOC->CRH |= GPIO_CRH_MODE13_1 | GPIO_CRH_CNF13_0;  /* alternate: use MODE13_0 for 10MHz */

  while (1)
  {
    GPIOC->BSRR = GPIO_BSRR_BR13;   /* LED on (active low on most boards) */
    delay_ms(500);
    GPIOC->BSRR = GPIO_BSRR_BS13;   /* LED off */
    delay_ms(500);
  }
}
