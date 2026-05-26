#define SIM_SCGC5       (*((volatile unsigned int*)0x40048038))
#define PORTB_PCR19     (*((volatile unsigned int*)0x4004A04C))
#define GPIOB_PDOR      (*((volatile unsigned int*)0x400FF040))
#define GPIOB_PDDR      (*((volatile unsigned int*)0x400FF054))

/* Protótipo da função de atraso */
void delayMs(int n);

int main(void) {
    
    // (1) Habilitar clock da porta B (Bit 10)
    SIM_SCGC5 |= (1 << 10);
    
    // (2) Configurar Pino 19 (Pin Control Register) como GPIO (Alt 1 -> Bit 8)
    PORTB_PCR19 = (1 << 8);
    
    // (3) Setar a direção do Pino como Saída (Bit 19 do PDDR)
    GPIOB_PDDR |= (1 << 19);
    
    /* Loop infinito para piscar o LED */
    while (1) {
        
        // (4) Habilitar saída / Ligar o LED (Nível lógico 0 descarrega o LED para o GND)
        GPIOB_PDOR &= ~(1 << 19);
        
        // (5) Função de espera (1000 ms = 1 segundo ligado)
        delayMs(1000);
        
        // (6) Desabilitar saída / Desligar o LED (Nível lógico 1 corta a corrente)
        GPIOB_PDOR |= (1 << 19);
        
        // (7) Função de espera (1000 ms = 1 segundo desligado)
        delayMs(1000);
        
        // Repetir passos (4)-(7) automaticamente pelo loop while
    }
    
    return 0;
}

/* --- Função de espera fornecida no Slide 2 --- */
// (Corrigido o 'Void' com V maiúsculo do slide para 'void' padrão do C)
void delayMs(int n) {
    int i;
    int j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7000; j++) {
            // Loop vazio para gastar ciclos de clock
        }
    }
}

