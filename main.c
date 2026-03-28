// Felipe Aihara, NUSP: 17889351

// Endereço do System Clock Gating Control Register 5
#define SIM_SCGC5 (*(volatile unsigned int*)0x40048038)
// Endereço do Port B Pin Control Register 19
#define PORTB_PCR19 (*(volatile unsigned int*)0x4004A04C)
// Endereço do GPIOB Port Direction and Data Register
#define GPIOB_PDDR (*(volatile unsigned int*)0x400FF054)
// Endereço do Port Toggle Output Register (0x400FF040 + offset = C)
#define GPIOB_PTOR (*(volatile unsigned int*)0x400FF04C)
// Endereço do Port Data Output Register (0x400FF040 + offset = 0)
#define GPIOB_PDOR (*(volatile unsigned int*)0x400FF040)

int main(void) {
    void delayMs(int n);
    SIM_SCGC5 |= (1<<10); // (1) Habilita clock da porta B
    PORTB_PCR19 |= (1<<8); // (2) Configura pino 19 como GPIO
    GPIOB_PDDR |= (1<<19); // (3) Seta a direção do pino como OUTPUT
    while (1) {
        /*USANDO O PDOR:
        GPIOB_PDOR &= ~(1<<19); // (4) Habilita a saída
        delayMs(2000); // (5) Função de espera
        GPIOB_PDOR |= (1<<19); // (6) Desabilita a saída
        delayMs(2000); // (7) Função de espera
        */
        GPIOB_PTOR |= (1<<19);
        delayMs(2000);
    }
}

void delayMs(int n) {
    int i;
    int j;
    for (i = 0; i < n; i++) {
        for (j = 0; j <7000; j++) {
            __asm("nop");
        }
    }
}

/* NOTAS:
- Outra opção para o GPIOB_PORTB seria o endereço (0xF80FF040 + offset = 14). Esse é o endereço para o GPIOB_PDDR com o bus AHB
(Advanced High-Performance Bus, que é muito mais rápido).
*/