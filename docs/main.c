 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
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
