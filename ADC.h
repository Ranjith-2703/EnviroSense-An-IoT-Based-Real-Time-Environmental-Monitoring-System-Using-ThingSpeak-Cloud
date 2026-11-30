// FUNCTION DECLARATIONS
void ADC_Init(void);
unsigned int LM35_Read(void);
unsigned int POT_Read(void);
unsigned int LM35_Temperature(void);
float POT_Voltage(void);

// FUNCTION DEFINITIONS

void ADC_Init(void)
{
    PINSEL1 = 0x05000000;
    ADCR = 0x00200400;
}

unsigned int LM35_Read(void)
{
    unsigned int adcvalue;

    ADCR = 0x00200402;
    ADCR |= (1 << 24);

    while (!(ADDR & 0x80000000));

    adcvalue = (ADDR >> 6) & 0x3FF;

    return adcvalue;
}

unsigned int POT_Read(void)
{
    unsigned int potvalue;

    ADCR = 0x00200404;
    ADCR |= (1 << 24);

    while (!(ADDR & 0x80000000));

    potvalue = (ADDR >> 6) & 0x3FF;

    return potvalue;
}

unsigned int LM35_Temperature(void)
{
    unsigned int adcvalue;
    unsigned int voltage_mv;

    adcvalue = LM35_Read();

    voltage_mv = (adcvalue * 3300U) / 1023U;

    return voltage_mv / 10;
}

float POT_Voltage(void)
{
    unsigned int potvalue;

    potvalue = POT_Read();

    return (potvalue / 1023.0) * 3.3;
}
