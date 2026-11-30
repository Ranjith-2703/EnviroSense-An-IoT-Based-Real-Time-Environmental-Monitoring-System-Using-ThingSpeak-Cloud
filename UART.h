#include <string.h>
#define FOSC       12000000
#define CCLK       (5 * FOSC)
#define PCLK       (CCLK / 4)
#define BAUD       9600
#define DIVISOR    (PCLK / (16 * BAUD))
// FUNCTION DECLARATIONS

void UART0_Init(void);
void UART0_Tx(char ch);
void UART0_Str(char *str);
void UART0_Clear(void);
int UART0_WaitFor(char *expected, unsigned int timeout_ms);
void UART0_Collect(unsigned int timeout_ms);

char uart_response[300];
unsigned int uart_index;

// FUNCTION DEFINITIONS

void UART0_Init(void)
{
    PINSEL0 = (PINSEL0 & ~0x0F) | 0x05;

    U0LCR = 0x83;

    U0DLL = DIVISOR & 0xFF;
    U0DLM = (DIVISOR >> 8) & 0xFF;

    U0LCR = 0x03;
}

void UART0_Tx(char ch)
{
    while (!(U0LSR & 0x20));

    U0THR = ch;
}

void UART0_Str(char *str)
{
    while (*str)
    {
        UART0_Tx(*str++);
    }
}

void UART0_Clear(void)
{
    while (U0LSR & 0x01)
    {
        (void)U0RBR;
    }

    uart_index = 0;
    uart_response[0] = '\0';
}

int UART0_WaitFor(char *expected, unsigned int timeout_ms)
{
    unsigned int t;
    volatile unsigned int d;
    char ch;

    for (t = 0; t < timeout_ms; t++)
    {
        for (d = 0; d < 10000; d++)
        {
            if (U0LSR & 0x01)
            {
                ch = U0RBR;

                if (uart_index < 299)
                {
                    uart_response[uart_index++] = ch;
                    uart_response[uart_index] = '\0';
                }

                if (strstr(uart_response, expected) != 0)
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

void UART0_Collect(unsigned int timeout_ms)
{
    unsigned int t;
    volatile unsigned int d;
    char ch;

    for (t = 0; t < timeout_ms; t++)
    {
        for (d = 0; d < 10000; d++)
        {
            if (U0LSR & 0x01)
            {
                ch = U0RBR;

                if (uart_index < 299)
                {
                    uart_response[uart_index++] = ch;
                    uart_response[uart_index] = '\0';
                }
            }
        }
    }
}
