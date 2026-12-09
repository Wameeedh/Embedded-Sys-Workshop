#include "main.h"

extern UART_HandleTypeDef huart1;

uint8_t RxData;
volatile uint8_t RxFlag = 0;

uint8_t LED_ON_MSG[]  = "LED: ON\r\n";
uint8_t LED_OFF_MSG[] = "LED: OFF\r\n";

void UART_Interrupt(void)
{
    HAL_UART_Receive_IT(&huart1, &RxData, 1);

    while (1)
    {
        if (RxFlag == 1)
        {
            RxFlag = 0;

            switch (RxData)
            {
                case '1':
                    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,
                                      GPIO_PIN_RESET);

                    HAL_UART_Transmit(&huart1, LED_ON_MSG,
                                      sizeof(LED_ON_MSG) - 1,
                                      1000);
                    break;

                case '0':
                    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,
                                      GPIO_PIN_SET);

                    HAL_UART_Transmit(&huart1, LED_OFF_MSG,
                                      sizeof(LED_OFF_MSG) - 1,
                                      1000);
                    break;

                default:
                    break;
            }

            HAL_UART_Receive_IT(&huart1, &RxData, 1);
        }

        /* Other application tasks */
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        RxFlag = 1;
    }
}