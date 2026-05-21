#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/devicetree.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pwm_z42.h>
#include <stdbool.h>

#define PERIODO_MAX_PWM 1000

/* Pinos extraídos via Device Tree */
#define NOH_LED_R  DT_NODELABEL(red_led)
#define NOH_LED_G  DT_NODELABEL(green_led)

#define PINO_LED_R DT_GPIO_PIN(NOH_LED_R, gpios)
#define PINO_LED_G DT_GPIO_PIN(NOH_LED_G, gpios)

static const struct device *porta_serial = DEVICE_DT_GET(DT_NODELABEL(uart0));

/* --- Funções Auxiliares de Serial --- */
static void envia_char(uint8_t caractere) { 
    uart_poll_out(porta_serial, caractere); 
}

static void envia_texto(const char *texto) { 
    while (*texto) {
        envia_char(*texto++);
    }
}

static uint8_t recebe_char(void) {
    uint8_t caractere_lido;
    while (uart_poll_in(porta_serial, &caractere_lido) != 0) {
        // Aguarda caractere
    }
    return caractere_lido;
}

static void envia_numero_inteiro(uint32_t valor) {
    char buffer_num[11]; 
    int pos = 10; 
    buffer_num[pos] = '\0';
    
    if (valor == 0) { 
        envia_char('0'); 
        return; 
    }
    
    while (valor > 0 && pos > 0) { 
        buffer_num[--pos] = '0' + (valor % 10); 
        valor /= 10; 
    }
    envia_texto(&buffer_num[pos]);
}

static int ler_entrada_terminal(char *buffer, int tamanho_max) {
    int indice = 0; 
    uint8_t caractere_atual;
    
    while (indice < tamanho_max - 1) {
        caractere_atual = recebe_char();
        
        if (caractere_atual == '\r' || caractere_atual == '\n') { 
            if (indice == 0) continue; 
            envia_texto("\r\n"); 
            break; 
        }
        
        if (caractere_atual == '\b' || caractere_atual == 0x7F) { 
            if (indice > 0) { 
                indice--; 
                envia_texto("\b \b"); 
            } 
            continue; 
        }
        
        if (caractere_atual < 0x20 || caractere_atual > 0x7E) continue;
        
        envia_char(caractere_atual); 
        buffer[indice++] = (char)caractere_atual;
    }
    buffer[indice] = '\0'; 
    return indice;
}

/* --- Setup de Hardware --- */
static void iniciar_registradores_tpm(void) {
    SIM->SCGC6 |= SIM_SCGC6_TPM2_MASK;
    k_busy_wait(1000);
    TPM2->SC = 0;
    k_busy_wait(1000);
    TPM2->CNT = 0;
    TPM2->STATUS = 0xFF;
}

/* --- Fluxo Principal --- */
int main(void)
{
    envia_texto("\r\n=== SISTEMA INICIADO ===\r\n");

    // Inicialização do hardware extraída para a função acima
    iniciar_registradores_tpm();

    pwm_tpm_Init(TPM2, TPM_PLLFLL, PERIODO_MAX_PWM, TPM_CLK, PS_128, EDGE_PWM);

    // Configuração dos canais PWM
    pwm_tpm_Ch_Init(TPM2, 0, TPM_PWM_H, GPIOB, PINO_LED_R);
    pwm_tpm_Ch_Init(TPM2, 1, TPM_PWM_H, GPIOB, PINO_LED_G);

    // LEDs iniciam "apagados" (ou nível correspondente ao período máximo)
    pwm_tpm_CnV(TPM2, 0, PERIODO_MAX_PWM);
    pwm_tpm_CnV(TPM2, 1, PERIODO_MAX_PWM);

    envia_texto("--- Controle do LED Laranja ---\r\n\r\n");

    char buffer_leitura[8];
    int valor_intensidade;
    bool entrada_valida;

    for (;;) {
        // Loop de validação reestruturado com do-while
        do {
            entrada_valida = true;
            envia_texto("Digite a intensidade (0 a 100): ");
            int tamanho_str = ler_entrada_terminal(buffer_leitura, sizeof(buffer_leitura));
            
            if (tamanho_str <= 0) {
                entrada_valida = false;
            } else {
                for (int i = 0; i < tamanho_str; i++) {
                    if (!isdigit((unsigned char)buffer_leitura[i])) { 
                        entrada_valida = false; 
                        break; 
                    }
                }
            }

            if (!entrada_valida) { 
                envia_texto("  Erro: utilize apenas numeros.\r\n"); 
                continue; 
            }
            
            valor_intensidade = atoi(buffer_leitura);
            if (valor_intensidade < 0 || valor_intensidade > 100) {
                entrada_valida = false;
                envia_texto("  Erro: valor fora do limite.\r\n"); 
            }

        } while (!entrada_valida);

        // Cálculo dos pulsos
        uint32_t offset = (valor_intensidade * PERIODO_MAX_PWM) / 100;
        uint32_t pulso_vermelho = PERIODO_MAX_PWM - offset;
        uint32_t pulso_verde = PERIODO_MAX_PWM - (offset * 75) / 100;

        // Aplicação nos registradores
        pwm_tpm_CnV(TPM2, 0, (int)pulso_vermelho);
        pwm_tpm_CnV(TPM2, 1, (int)pulso_verde);

        // Feedback no terminal
        envia_texto("-> ");
        envia_numero_inteiro(valor_intensidade);
        envia_texto("%  |  CnV Vermelho = ");
        envia_numero_inteiro(pulso_vermelho);
        envia_texto("  Verde = ");
        envia_numero_inteiro(pulso_verde);
        envia_texto("\r\n\r\n");
    }
}