typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

#define SIM_SCGC5   (*((volatile uint32_t*)0x40048038))
#define SIM_SCGC6   (*((volatile uint32_t*)0x4004803C))

#define PORTB_PCR19 (*((volatile uint32_t*)0x4004A04C)) // LED Verde
#define PORTD_PCR1  (*((volatile uint32_t*)0x4004C004)) // LED Azul
#define PORTE_PCR20 (*((volatile uint32_t*)0x4004D050)) // ADC0_SE0 (Entrada)

#define GPIOB_PSOR  (*((volatile uint32_t*)0x400FF044)) // Set Output (Desliga)
#define GPIOB_PCOR  (*((volatile uint32_t*)0x400FF048)) // Clear Output (Liga)
#define GPIOB_PDDR  (*((volatile uint32_t*)0x400FF054)) // Data Direction

#define GPIOD_PSOR  (*((volatile uint32_t*)0x400FF0C4)) // Set Output (Desliga)
#define GPIOD_PCOR  (*((volatile uint32_t*)0x400FF0C8)) // Clear Output (Liga)
#define GPIOD_PDDR  (*((volatile uint32_t*)0x400FF0D4)) // Data Direction

#define ADC0_SC1A   (*((volatile uint32_t*)0x4003B000)) // Status and Control 1A
#define ADC0_CFG1   (*((volatile uint32_t*)0x4003B008)) // Configuration 1
#define ADC0_RA     (*((volatile uint32_t*)0x4003B010)) // Data Result A


void init_LEDs(void) {
    SIM_SCGC5 |= (1 << 10) | (1 << 12);

    PORTB_PCR19 = (1 << 8); 
    PORTD_PCR1  = (1 << 8); 

    GPIOB_PDDR |= (1 << 19);
    GPIOD_PDDR |= (1 << 1);

    GPIOB_PSOR |= (1 << 19);
    GPIOD_PSOR |= (1 << 1);
}

void init_ADC(void) {
    SIM_SCGC5 |= (1 << 13);
    SIM_SCGC6 |= (1 << 27);

    PORTE_PCR20 &= ~(7 << 8); 
    ADC0_CFG1 = (1 << 2); 
}

uint16_t read_ADC(uint8_t channel) {
    ADC0_SC1A = channel;

    while (!(ADC0_SC1A & (1 << 7)));

    return ADC0_RA;
}

int main(void) {
    uint16_t valor_adc;

    init_LEDs();
    init_ADC();

    for(;;) {
        valor_adc = read_ADC(0);

        if (valor_adc > 3800) { 
            GPIOD_PCOR |= (1 << 1);  
            GPIOB_PSOR |= (1 << 19); 
        } 
        else if (valor_adc < 300) {
            GPIOB_PCOR |= (1 << 19); 
            GPIOD_PSOR |= (1 << 1);  
        } 
        else {
            GPIOB_PSOR |= (1 << 19); 
            GPIOD_PSOR |= (1 << 1);  
        }
    }

    return 0;
}