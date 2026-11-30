#include <stdio.h>
// WIFI CONFIGURATION

#define WIFI_SSID       "iQoo Z7 5G"
#define WIFI_PASSWORD   "1234567890"

#define THINGSPEAK_KEY  "T79LAHSVHCQV15Y6"

// FUNCTION DECLARATIONS

void ESP01_Status(char *msg1, char *msg2);
int ESP01_Command(char *cmd, char *expected, unsigned int timeout);
int ESP01_Init(void);
void ESP01_SendSensorData(void);

// FUNCTION DEFINITIONS

void ESP01_Status(char *msg1, char *msg2)
{
    LCD_COMMAND(0x01);

    LCD_COMMAND(0x80);
    LCD_STRING((unsigned char *)msg1);

    LCD_COMMAND(0xC0);
    LCD_STRING((unsigned char *)msg2);
}

int ESP01_Command(char *cmd, char *expected, unsigned int timeout)
{
    UART0_Clear();

    UART0_Str(cmd);
    UART0_Str("\r\n");

    return UART0_WaitFor(expected, timeout);
}

int ESP01_Init(void)
{
    char command[100];

    ESP01_Status("ESP INITIALIZE", "Please wait");

    if (!ESP01_Command("AT", "OK", 3000))
    {
        ESP01_Status("ESP ERROR", "AT FAILED");
        return 0;
    }

    ESP01_Status("AT COMMAND", "SUCCESS");

    ESP01_Command("ATE0", "OK", 3000);

    if (!ESP01_Command("AT+CWMODE=1", "OK", 3000))
    {
        ESP01_Status("WIFI MODE", "FAILED");
        return 0;
    }

    if (!ESP01_Command("AT+CIPMUX=0", "OK", 3000))
    {
        ESP01_Status("TCP CONFIG", "FAILED");
        return 0;
    }

    ESP01_Status("WIFI CONNECT", "Please wait");

    sprintf(command,
            "AT+CWJAP=\"%s\",\"%s\"",
            WIFI_SSID,
            WIFI_PASSWORD);

    if (!ESP01_Command(command, "OK", 25000))
    {
        ESP01_Status("WIFI CONNECT", "FAILED");
        return 0;
    }

    ESP01_Status("WIFI CONNECTED", "SUCCESS");

    return 1;
}

void ESP01_SendSensorData(void)
{
    unsigned int temperature;
    unsigned int pot_mv;

    char command[40];
    char request[200];

    // READ SENSOR VALUES

    temperature = LM35_Temperature();

    pot_mv = (unsigned int)(POT_Voltage() * 1000.0 + 0.5);

    // DISPLAY SENSOR VALUES

    LCD_COMMAND(0x01);

    LCD_COMMAND(0x80);

    sprintf(command, "Temp=%u C", temperature);
    LCD_STRING((unsigned char *)command);

    LCD_COMMAND(0xC0);

    sprintf(command, "POT=%u.%02u V",pot_mv / 1000,(pot_mv % 1000) / 10);

    LCD_STRING((unsigned char *)command);

    // CONNECT TO THINGSPEAK

    if (!ESP01_Command(
        "AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80",
        "CONNECT",
        10000))
    {
        ESP01_Status("TCP CONNECT", "FAILED");
        return;
    }

    ESP01_Status("TCP CONNECT", "SUCCESS");

    // CREATE HTTP REQUEST

    sprintf(request,
        "GET /update?api_key=%s&field1=%u&field2=%u HTTP/1.1\r\n"
        "Host: api.thingspeak.com\r\n"
        "Connection: close\r\n\r\n",
        THINGSPEAK_KEY,
        temperature,
        pot_mv);

    // SEND DATA LENGTH

    sprintf(command, "AT+CIPSEND=%u",
            (unsigned int)strlen(request));

    if (!ESP01_Command(command, ">", 5000))
    {
        ESP01_Status("DATA SEND", "FAILED");
        return;
    }

    // TRANSMIT SENSOR DATA

    UART0_Str(request);

    if (!UART0_WaitFor("SEND OK", 10000))
    {
        ESP01_Status("DATA SEND", "FAILED");
        return;
    }

    ESP01_Status("DATA TRANSMIT", "SUCCESS");

    // CHECK HTTP RESPONSE

    UART0_Collect(3000);

    if (strstr(uart_response, "200 OK") != 0)
    {
        ESP01_Status("THINGSPEAK", "HTTP 200 OK");
    }
    else
    {
        ESP01_Status("REQUEST SENT", "CHECK CLOUD");
    }

    // CLOSE TCP CONNECTION

    ESP01_Command("AT+CIPCLOSE", "OK", 3000);
}
