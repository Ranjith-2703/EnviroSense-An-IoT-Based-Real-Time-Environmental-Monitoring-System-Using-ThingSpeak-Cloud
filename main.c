#include <LPC21xx.h>

#include "LCDHEADER.h"
#include "ADC.h"
#include "UART.h"
#include "ESP01.h"

int main(void)
{
    LCD_INIT();

    ADC_Init();

    UART0_Init();

    while (!ESP01_Init());

    while (1)
    {
        ESP01_SendSensorData();
    }
}


