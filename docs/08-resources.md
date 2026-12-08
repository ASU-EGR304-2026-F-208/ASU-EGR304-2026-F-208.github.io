---
title: Resources
---

## Overview

This page holds the code for the Inertial Measurement and Display Board, which sits in the middle of the team's communication chain. It reads the direction command from the Distance Sensor Board, decides on an output direction, and sends that direction to the Motor Actuation Board. It also prints its inputs and outputs to a UART terminal (PuTTY) for debugging.

## How the Code Works

* **Reading the distance sensor board:** `readInputs()` reads two digital lines from Caden's board on RF7 (CW) and RF5 (CCW) and converts them into a direction:

| RF7 (CW) | RF5 (CCW) | Direction |
| --- | --- | --- |
| LOW | LOW | STOP |
| HIGH | LOW | CWISE |
| LOW | HIGH | CCWISE |
| HIGH | HIGH | STOP (invalid) |

* **IMU direction:** In this version, the IMU's direction is simulated with the debug push button on RA7. Each press cycles through STOP → CWISE → CCWISE and toggles the indicator LED on RE0. The button is debounced for 20 ms, and the code waits for it to be released before continuing.
* **Sending to the actuation board:** The selected direction is sent to Emma's board on two output lines, RA4 (CW) and RA3 (CCW), using the same two-line format.
* **Debug output:** Every loop, the board prints its input and output values over UART1, so the communication chain can be watched live in a terminal.
* **Comparison logic:** The code includes a check, currently commented out, that stops the output when the IMU and distance sensor directions disagree. It was disabled during testing so each board's signal could be checked on its own.

## Code (main.c)

```c
#include <xc.h>
#include <stdint.h>

#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/uart/uart1.h"
#include "board/board.h"

#define BUTTON_MASK PIN7_MASK
#define DEBOUNCE_MS 20U

static void UART_Print(const char *str) {
    while (*str != '\0') {
        while (!UART1_IsTxReady()) {}

        UART1_Write((uint8_t)*str);
        str++;
    }
}

typedef enum {
  STOP,
  CWISE,
  CCWISE,
} turn_type_t;

turn_type_t readInputs(void) {
    UART_Print("Input Values: ");
  if (((PORTF & PIN7_MASK) == 0) &&
      ((PORTF & PIN5_MASK) == 0)) {
      UART_Print("Stop\r\n");
    return STOP;
  }

  if (((PORTF & PIN7_MASK) != 0) &&
      ((PORTF & PIN5_MASK) == 0)) {
      UART_Print("Cwise\r\n");
    return CWISE;
  }
  if (((PORTF & PIN7_MASK) == 0) &&
      ((PORTF & PIN5_MASK) != 0)) {
      UART_Print("CCwise\r\n");
    return CCWISE;
  }
    return STOP;
}

void stopDirection(void) {
  LATA &= ~PIN4_MASK;
  LATA &= ~PIN3_MASK;
}

void CwiseDirection(void) {
  LATA |= PIN4_MASK;
  LATA &= ~PIN3_MASK;
}

void CCwiseDirection(void) {
  LATA &= ~PIN4_MASK;
  LATA |=  PIN3_MASK;
}

int main(void) {
    SYSTEM_Initialize();
    BOARD_Initialize();

    uint8_t count = 0;
    turn_type_t IMU_state = STOP;
    turn_type_t IR_State;

    while (1) {
      IR_State = readInputs();
      __delay_ms(500);
      if ((PORTA & BUTTON_MASK) == 0) {
        __delay_ms(DEBOUNCE_MS);

        if ((PORTA & BUTTON_MASK) == 0) {
          IMU_state = (count++ % 3);
          LATE ^= PIN0_MASK;
        }
        while ((PORTA & BUTTON_MASK) == 0U){} // Wait for button to Be Released
      }

      /*if (IMU_state != IR_State) {
        IMU_state = STOP;
        UART_Print("DIFFERENT\r\n");
      } */

        UART_Print("Output Values: ");
        switch (IMU_state) {
          case STOP: {
            stopDirection();
            UART_Print("STOP\r\n");
            break;
          }
          case CWISE: {
            CwiseDirection();
            UART_Print("CWISE\r\n");
            break;
          }
          case CCWISE: {
            CCwiseDirection();
            UART_Print("CCWISE\r\n");
            break;
          }
        }
    }
}
```
