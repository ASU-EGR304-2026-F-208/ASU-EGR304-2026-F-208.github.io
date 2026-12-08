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
## Reflection

### Lessons Learned

1. **Check component ratings before committing to a design.** Our original plan used a 12 V linear actuator, but the FAN8100N motor driver is only rated for 9 V and 1.5 A. Because the driver was chosen first, the actuator had to change twice, and the final prototype demonstrates the motor output with LEDs. Comparing every part's voltage and current ratings at the start would have saved a lot of redesign.

2. **Parts that depend on each other should be chosen together.** The motor driver and actuator limit each other's options, so picking one before the other narrowed our choices to parts that were barely compatible. A better approach is to list the load's requirements first and then choose a driver that meets them.

3. **Simple communication is easier to debug.** We sent commands between boards over two plain digital lines (CW and CCW) instead of serial messages. Each line could be checked with a multimeter or an LED, which made integration much faster and gave fewer ways for the boards to disagree.

4. **Plan for a board failing.** Our first design daisy-chained all three boards, so if the middle board failed, the actuator would receive nothing. Adding a direct connection from the distance sensor board to the actuation board removed that single point of failure. Thinking through failure cases early leads to a more reliable system.

5. **Agree on the connector pinout and a shared ground early.** Every board had to follow the same team connector standard and share a common ground for the signals to read correctly. Writing the pinout down once and building every board from that same document keeps the boards compatible.

6. **Test each board on its own before connecting them.** Problems were much easier to find when each subsystem had already been confirmed working by itself. Features like using a push button to stand in for the IMU let us test the communication chain before every sensor was fully working.

7. **Build debugging into the design.** Test points, debug LEDs, push buttons, and UART print statements made it possible to see what each board was doing without probing directly on the components. These cost very little and saved a lot of time.

8. **Review the schematic carefully before ordering the PCB.** Small mistakes in KiCad, such as mismatched net labels or wrong voltage labels, become real problems on the finished board. Running the electrical rules check and having a teammate review the schematic catches many of these before fabrication.

9. **Have a backup plan for the final demonstration.** When the actuator would not work with our driver, using LEDs still let us demonstrate bidirectional control and the full communication chain. Planning a simpler fallback meant a single part problem did not stop the whole project.

10. **Document as you go.** Keeping the website updated after each assignment was much easier than rebuilding it at the end. Decisions and their reasons are easy to forget, and good documentation is what lets someone else understand and repeat the design.

### Recommendations for Future Students

1. Learn the basics of KiCad, including schematic capture, footprints, and the electrical and design rules checks, before the class starts, because the PCB assignments move quickly.
2. Read the datasheet for every major component and record its voltage and current limits in one place, so you can see right away whether your parts are compatible.
3. Agree on your team's connector pinout, signal format, and shared ground in the first few weeks, and do not change them without telling the whole team.
4. Order parts and PCBs as early as possible and buy a few spares, because shipping delays and damaged parts leave little time to recover near the end of the semester.
5. Practice with MPLAB X, MCC, and Git on the Curiosity Nano early in the semester, so the coding and website work does not pile up at the end.