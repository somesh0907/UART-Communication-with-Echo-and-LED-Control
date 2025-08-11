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
