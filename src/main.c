/* --- Definição dos Endereços dos Registradores --- */
#define SIM_SCGC5 (*((volatile unsigned int *)0x40048038))
#define PORTB_PCR19 (*((volatile unsigned int *)0x4004A04C))
#define GPIOB_PDOR (*((volatile unsigned int *)0x400FF040))
#define GPIOB_PDDR (*((volatile unsigned int *)0x400FF054))

void delayMs(int n);

int main(void)
{

    SIM_SCGC5 |= (1 << 10);
    PORTB_PCR19 = (1 << 8);
    GPIOB_PDDR |= (1 << 19);
    while (1)
    {
        GPIOB_PDOR &= ~(1 << 19);
        delayMs(1000);
        GPIOB_PDOR |= (1 << 19);
        delayMs(1000);
    }

    return 0;
}
void delayMs(int n)
{
    volatile int i;
    volatile int j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < 3500; j++)
        {
        }
    }
}
