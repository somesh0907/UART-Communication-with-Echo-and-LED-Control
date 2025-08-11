# UART Communication with LED Control on 8051

## Project Overview

This project demonstrates UART communication on the 8051 microcontroller at 9600 baud rate. It receives characters from a PC serial terminal, echoes them back, and controls an LED connected to P1.0 based on received commands. Sending '1' turns the LED ON, and sending '0' turns it OFF.

## Hardware Setup

- **Microcontroller:** 8051 (e.g., AT89C51)  
- **UART Interface:** Connect microcontroller UART pins (RXD, TXD) to a USB-to-Serial converter for PC connection  
- **LED:** Connected to P1.0 through a current limiting resistor  
- **PC Software:** Serial terminal application (PuTTY, TeraTerm, etc.) configured to 9600 baud, 8N1  

## Code Explanation

#include <reg51.h>

#define LED P1_0

void UART_Init(void);
void UART_Tx(char);
char UART_Rx(void);

void main() {
    char received;

    UART_Init();
    LED = 0; // LED off initially

    while(1) {
        received = UART_Rx();   // Receive character from UART
        UART_Tx(received);      // Echo it back

        if(received == '1') {
            LED = 1;            // Turn ON LED
        } else if(received == '0') {
            LED = 0;            // Turn OFF LED
        }
    }
}

void UART_Init(void) {
    SCON = 0x50;   // 8-bit UART mode, receiver enabled
    TMOD |= 0x20;  // Timer1 mode 2, 8-bit auto-reload
    TH1 = 0xFD;    // 9600 baud rate @ 11.0592 MHz
    TR1 = 1;       // Start Timer1
    TI = 1;        // Set transmit interrupt flag
}

void UART_Tx(char c) {
    SBUF = c;
    while(!TI);
    TI = 0;
}

char UART_Rx(void) {
    while(!RI);
    RI = 0;
    return SBUF;
}


## How to Use

1. Compile the code using Keil µVision IDE for the 8051 microcontroller.
2. Load the generated HEX file into your 8051 development board or simulate using Proteus.
3. Connect the UART pins to a USB-to-Serial adapter and open a serial terminal on the PC.
4. Set the terminal to 9600 baud, 8 data bits, no parity, 1 stop bit (8N1).
5. Type characters in the terminal; the microcontroller will echo them back.
6. Send '1' to turn ON the LED connected to P1.0, send '0' to turn it OFF.

## Extending the Project

* Add commands to control multiple LEDs or other peripherals.
* Implement command parsing to support strings or numbers.
* Add error checking or checksum for reliable communication.
* Integrate with sensors and send sensor data over UART.

---

## Contact and Support

If you have questions or want to contribute, please open an issue or submit a pull request.

---

**Thank you for exploring the UART Communication with LED Control project!**

```

