#include "main.h"

extern UART_HandleTypeDef huart1;

uint8_t RxData;

uint8_t LED_ON_MSG[]  = "LED: ON\r\n";
uint8_t LED_OFF_MSG[] = "LED: OFF\r\n";

void UART_Polling(void)
{
    while (1)
    {
        if (HAL_UART_Receive(&huart1, &RxData, 1,
                             HAL_MAX_DELAY) == HAL_OK)
        {
            switch (RxData)
            {
                case '1':
                    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,
                                      GPIO_PIN_RESET);

                    HAL_UART_Transmit(&huart1, LED_ON_MSG,
                                      sizeof(LED_ON_MSG) - 1,
                                      HAL_MAX_DELAY);
                    break;

                case '0':
                    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,
                                      GPIO_PIN_SET);

                    HAL_UART_Transmit(&huart1, LED_OFF_MSG,
                                      sizeof(LED_OFF_MSG) - 1,
                                      HAL_MAX_DELAY);
                    break;

                default:
                    break;
            }
        }
    }
}