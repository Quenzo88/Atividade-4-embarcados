#include "MKL25Z4.h"

void init_LEDs(void) {
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTD_MASK;

    PORTB->PCR[19] = PORT_PCR_MUX(1); 
    PORTD->PCR[1] = PORT_PCR_MUX(1);  
    GPIOB->PDDR |= (1 << 19);
    GPIOD->PDDR |= (1 << 1);

    GPIOB->PSOR |= (1 << 19); 
    GPIOD->PSOR |= (1 << 1);  
}

void init_ADC(void) {

    SIM->SCGC6 |= SIM_SCGC6_ADC0_MASK;
    SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK;

    PORTE->PCR[20] &= ~PORT_PCR_MUX_MASK; 

    ADC0->CFG1 = ADC_CFG1_MODE(1); 
}

uint16_t read_ADC(uint8_t channel) {

    ADC0->SC1[0] = channel;

    while (!(ADC0->SC1[0] & ADC_SC1_COCO_MASK));

    return ADC0->R[0];
}

int main(void) {
    uint16_t valor_adc;

    init_LEDs();
    init_ADC();

    for(;;) {
        valor_adc = read_ADC(0);


        if (valor_adc > 3800) { 

            GPIOD->PCOR |= (1 << 1);  
            GPIOB->PSOR |= (1 << 19); 
        } 
        else if (valor_adc < 300) {
 
            GPIOB->PCOR |= (1 << 19); 
            GPIOD->PSOR |= (1 << 1);  
        } 
        else {
       
            GPIOB->PSOR |= (1 << 19); 
            GPIOD->PSOR |= (1 << 1);  
        }
    }

    return 0;
}