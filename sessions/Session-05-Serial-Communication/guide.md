# STM32 UART — Bluetooth-Controlled LED

The objective of this practical session is to control the onboard LED of the STM32 Blue Pill using a Bluetooth module (HC-05) and a Bluetooth serial terminal.

We will implement two approaches:

- UART communication using polling.
- UART communication using interrupts.

## 1. Expected Behavior

| Received Character | Action | Response |
|---|---|---|
| `1` | Turn LED ON | `LED: ON` |
| `0` | Turn LED OFF | `LED: OFF` |

The response is transmitted back to the Bluetooth serial terminal.

## 2. Hardware Connections

Connect the HC-05 Bluetooth module to the STM32 Blue Pill:

| STM32 | HC-05 |
|---|---|
| PA9 (USART1_TX) | RXD |
| PA10 (USART1_RX) | TXD |
| GND | GND |
| Appropriate power supply | VCC |

Use a power supply suitable for your HC-05 board. Common HC-05 breakout boards accept 5V on VCC, but the UART logic operates at 3.3V.

The onboard LED is connected to PC13 and is active-low:

- `GPIO_PIN_RESET` → LED ON.
- `GPIO_PIN_SET` → LED OFF.

## 3. STM32CubeMX Configuration

### GPIO Configuration

Configure PC13 as follows:

| Parameter | Value |
|---|---|
| Mode | GPIO_Output |
| Output Type | Push-Pull |
| Pull-up/Pull-down | No Pull |
| Speed | Low |
| Initial Output Level | High |
| User Label | LED |

### USART1 Configuration

Go to **Connectivity > USART1** and select `Asynchronous`.

| Parameter | Value |
|---|---|
| Baud Rate | 9600 Bits/s |
| Word Length | 8 Bits |
| Parity | None |
| Stop Bits | 1 |
| Data Direction | Receive and Transmit |
| Hardware Flow Control | None |

Make sure the HC-05 is configured to use 9600 baud in data mode.

Generate the project using STM32CubeIDE.

---

## 4. Example 1 — UART Polling Mode

In polling mode, the CPU continuously checks the UART peripheral while waiting for incoming data.

There is no need to enable USART1 interrupts or DMA in CubeMX.

### Declare the Variables

Inside `USER CODE BEGIN PV`:

```c
uint8_t RxData;

uint8_t LED_ON_MSG[]  = "LED: ON\r\n";
uint8_t LED_OFF_MSG[] = "LED: OFF\r\n";
```

### Main Loop

Add the following code inside the main `while(1)` loop, in the protected user code section:

```c
if (HAL_UART_Receive(&huart1, &RxData, 1, HAL_MAX_DELAY) == HAL_OK)
{
    if (RxData == '1')
    {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

        HAL_UART_Transmit(&huart1, LED_ON_MSG,
                          sizeof(LED_ON_MSG) - 1, HAL_MAX_DELAY);
    }
    else if (RxData == '0')
    {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);

        HAL_UART_Transmit(&huart1, LED_OFF_MSG,
                          sizeof(LED_OFF_MSG) - 1, HAL_MAX_DELAY);
    }
}
```

### How Does It Work?

1. The CPU waits for an incoming byte.
2. If the received character is `1`, the LED turns ON.
3. If the received character is `0`, the LED turns OFF.
4. The STM32 transmits the corresponding response.
5. The CPU returns to waiting for another byte.

### Limitation

`HAL_UART_Receive()` is a blocking function.

While waiting for incoming data, the CPU cannot perform other operations in the main loop.

---

## 5. Example 2 — UART Interrupt Mode

In interrupt mode, the CPU can execute other instructions while waiting for incoming UART data.

When a byte is received, the UART interrupt is triggered and the corresponding callback function is executed.

### Enable USART1 Interrupt

Open STM32CubeMX and go to:

**Connectivity > USART1 > NVIC Settings**

Enable:

- USART1 global interrupt.

Regenerate the project.

### Declare the Variables

Inside `USER CODE BEGIN PV`:

```c
uint8_t RxData;

volatile uint8_t RxFlag = 0;

uint8_t LED_ON_MSG[]  = "LED: ON\r\n";
uint8_t LED_OFF_MSG[] = "LED: OFF\r\n";
```

### Start UART Reception

Inside `USER CODE BEGIN 2`, after peripheral initialization:

```c
HAL_UART_Receive_IT(&huart1, &RxData, 1);
```

This enables interrupt-based reception of one byte.

### Implement the Callback Function

Inside `USER CODE BEGIN 4`:

```c
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        RxFlag = 1;
    }
}
```

This function is automatically called by the HAL when the requested byte has been received.

The `volatile` keyword is used because `RxFlag` is modified inside an interrupt callback and accessed inside the main loop.

### Main Loop

Add the following code inside the main `while(1)` loop:

```c
if (RxFlag == 1)
{
    RxFlag = 0;

    if (RxData == '1')
    {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

        HAL_UART_Transmit(&huart1, LED_ON_MSG,
                          sizeof(LED_ON_MSG) - 1, 1000);
    }
    else if (RxData == '0')
    {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);

        HAL_UART_Transmit(&huart1, LED_OFF_MSG,
                          sizeof(LED_OFF_MSG) - 1, 1000);
    }

    HAL_UART_Receive_IT(&huart1, &RxData, 1);
}

/* Other application tasks can be executed here */
```

### How Does It Work?

1. The CPU enables interrupt-based UART reception.
2. The CPU continues executing the main loop.
3. A byte arrives through UART.
4. The USART1 interrupt is triggered.
5. The HAL executes `HAL_UART_RxCpltCallback()`.
6. The callback sets `RxFlag`.
7. The main loop processes the received character and transmits the response.
8. Interrupt-based reception is enabled again.

### Interrupt Execution Flow

```text
Incoming UART byte
        |
        v
USART1 Interrupt
        |
        v
USART1_IRQHandler()
        |
        v
HAL_UART_IRQHandler()
        |
        v
HAL_UART_RxCpltCallback()
        |
        v
RxFlag = 1
        |
        v
Main loop processes data
```

### Important Notes

- Keep interrupt handlers and callbacks as short as possible.
- Avoid blocking functions such as `HAL_Delay()` inside interrupt callbacks.
- `HAL_UART_Receive_IT()` must be called again to receive the next byte.
- Reception is interrupt-driven in this example, but transmission remains blocking.
- This simple implementation is suitable for individual commands. For continuous data streams, consider using a circular buffer or DMA.

---

## 6. Testing the Application

1. Build and flash the firmware using STM32CubeIDE.
2. Pair your phone with the HC-05 Bluetooth module.
3. Open a Bluetooth Classic serial terminal application.
4. Connect to the HC-05.
5. Send `1` or `0` as ASCII characters.

Expected output:

```text
> 1
LED: ON

> 0
LED: OFF

> 1
LED: ON
```

---

## 7. Polling vs Interrupt Mode

| Feature | Polling | Interrupt |
|---|---|---|
| Reception Function | HAL_UART_Receive() | HAL_UART_Receive_IT() |
| Blocking Reception | Yes | No |
| CPU Available While Waiting | No | Yes |
| NVIC Configuration | Not Required | Required |
| Callback Function | Not Required | Required |
| Implementation Complexity | Low | Medium |

## 8. Additional Challenge

Try extending the application to support more commands:

| Command | Action |
|---|---|
| `0` | Turn LED OFF |
| `1` | Turn LED ON |
| `2` | Toggle LED |
| `3` | Return current LED state |
| `?` | Display available commands |

Try also replacing the blocking transmission function with:

```c
HAL_UART_Transmit_IT();
```

Think about how you would manage transmission completion and reception of new commands without blocking the CPU.