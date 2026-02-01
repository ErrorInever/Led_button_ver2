
#include "main.h"
#include <stdint.h>

// GPIO registers
typedef struct {
  volatile uint32_t MODER;      // 0x00
  volatile uint32_t OTYPER;     // 0x04
  volatile uint32_t OSPEEDER;   // 0x08
  volatile uint32_t PUPDR;      // 0x0C
  volatile uint32_t IDR;        // 0x10
  volatile uint32_t ODR;        // 0x14
  volatile uint32_t BSRR;       // 0x18
  volatile uint32_t LCKR;       // 1C
  volatile uint32_t AFRL;       // 0x20
  volatile uint32_t AFRH;       // 0x24
} GPIO_custom_TypeDef;

// RCC registers
typedef struct {
  volatile uint32_t CR;            // 0x00
  volatile uint32_t PLLCFGR;       // 0x04
  volatile uint32_t CFGR;          // 0x08
  volatile uint32_t CIR;           // 0x0C
  uint32_t RESERVED[8];            // space 0x10 - 0x2C
  volatile uint32_t AHB1ENR;       // 0x30
} RCC_custom_TypeDef;

// GPIO interface
#define GPIO_A ((GPIO_custom_TypeDef *)0x40020000UL)
#define GPIO_C ((GPIO_custom_TypeDef *)0x40020800UL)
// RCC interface
#define RCC_custom ((RCC_custom_TypeDef *)0x40023800UL) 

int main(void) {
  //RCC on GPIO
  RCC_custom->AHB1ENR |= (1 << 0) | (1 << 2);
  //setup PA5 (output)
  GPIO_A->MODER &= ~(3 << (2 * 5));
  GPIO_A->MODER |= (1 << (2 * 5));
  //setup PC13 (input + pullup)
  GPIO_C->MODER &= ~(3 << (2 * 13));
  GPIO_C->PUPDR &= ~(3 << (2 * 13));
  GPIO_C->MODER |= (0 << (2 * 13));
  
  while (1) {
    // if button is pressed (IDR = 0)
    if(!(GPIO_C->IDR & (1 << 13))) {
        for(volatile uint32_t i = 0; i < 50000; i++); // debouncing
        if(!(GPIO_C->IDR & (1 << 13))) {
          GPIO_A->BSRR = (1 << 5);
        }
    } else {
      GPIO_A->BSRR = (1 << (5 + 16));
    }
  }

}


void Error_Handler(void) {
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
