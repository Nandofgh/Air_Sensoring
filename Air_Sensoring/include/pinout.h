#ifndef PINOUT_H
#define PINOUT_H

// Made by an AI to facilitate the use of this microcontroller

/* 
 * =============================================================================
 * MAPA DE PINOS (PINOUT) - ESP32 NodeMCU DevKit V1 (30 Pinos)
 * =============================================================================
 * Organizado na ordem física da placa (Vista de cima, USB-C voltado para baixo)
 */

// =============================================================================
// LADO ESQUERDO (De cima para baixo)
// =============================================================================

#define PIN_EN   0  // Pino de RESET físico (Botão EN/RST). Reinicia o ESP32. Não usar no código.
#define PIN_VP   36 // GPIO36 - Apenas Entrada. ADC1_CH0 (Analógico) / Sensor Hall integrado.
#define PIN_VN   39 // GPIO39 - Apenas Entrada. ADC1_CH3 (Analógico).
#define PIN_D34  34 // GPIO34 - Apenas Entrada. Sem pull-up interno. Bom para botões/sensores.
#define PIN_D35  35 // GPIO35 - Apenas Entrada. Sem pull-up interno. Bom para botões/sensores.
#define PIN_D32  32 // GPIO32 - Entrada/Saída Digital. ADC1_CH4 / Touch9.
#define PIN_D33  33 // GPIO33 - Entrada/Saída Digital. ADC1_CH5 / Touch8.
#define PIN_D25  25 // GPIO25 - Entrada/Saída Digital. ADC2_CH8 / DAC1 (Saída Analógica Real).
#define PIN_D26  26 // GPIO26 - Entrada/Saída Digital. ADC2_CH9 / DAC2 (Saída Analógica Real).
#define PIN_D27  27 // GPIO27 - Entrada/Saída Digital. ADC2_CH7 / Touch7.
#define PIN_D14  14 // GPIO14 - Entrada/Saída Digital. ADC2_CH6 / Touch6 / HSPI_CLK.
#define PIN_D12  12 // GPIO12 - Pino de Boot (MTDI). Deve iniciar em nível BAIXO. Touch5 / HSPI_MISO.
#define PIN_D13  13 // GPIO13 - Entrada/Saída Digital. ADC2_CH4 / Touch4 / HSPI_MOSI.
// [Pino Físico: GND] -> Terra comum do circuito.
// [Pino Físico: VIN] -> Entrada 5V externa regulada (ou Saída 5V se alimentado via USB-C).

// =============================================================================
// LADO DIREITO (De cima para baixo)
// =============================================================================

#define PIN_D23  23 // GPIO23 - Entrada/Saída Digital. VSPI_MOSI (SPI Padrão).
#define PIN_D22  22 // GPIO22 - Entrada/Saída Digital. I2C_SCL (Clock do Barramento I2C).
#define PIN_TX0  1  // GPIO1  - Pino de Transmissão UART0 (Serial do USB). Evite usar em projetos.
#define PIN_RX0  3  // GPIO3  - Pino de Recepção UART0 (Serial do USB). Evite usar em projetos.
#define PIN_D21  21 // GPIO21 - Entrada/Saída Digital. I2C_SDA (Dados do Barramento I2C).
#define PIN_D19  19 // GPIO19 - Entrada/Saída Digital. VSPI_MISO (SPI Padrão).
#define PIN_D18  18 // GPIO18 - Entrada/Saída Digital. VSPI_CLK  (SPI Padrão).
#define PIN_D5   5  // GPIO5  - Pino de Boot. Deve iniciar em nível ALTO. VSPI_CS0.
#define PIN_TX2  17 // GPIO17 - Entrada/Saída Digital. UART2_TX (Segunda Serial Livre).
#define PIN_RX2  16 // GPIO16 - Entrada/Saída Digital. UART2_RX (Segunda Serial Livre).
#define PIN_D4   4  // GPIO4  - Entrada/Saída Digital. ADC2_CH0 / Touch0.
#define PIN_D2   2  // GPIO2  - CONECTADO AO LED AZUL INTERNO. Pino de Boot (deve iniciar em BAIXO). Touch2.
#define PIN_D15  15 // GPIO15 - Pino de Boot (MTDO). Deve iniciar em nível ALTO. Touch3 / HSPI_CS0.
// [Pino Físico: GND] -> Terra comum do circuito.
// [Pino Físico: 3V3] -> Saída de energia regulada de 3.3V (Máx ~500mA).

/* 
 * =============================================================================
 * ⚠️ REGRAS DE HARDWARE E INSTRUÇÕES DE USO
 * =============================================================================
 * 
 * 1. LIMITAÇÃO DO WI-FI (ADC2):
 *    Quando o Wi-Fi está ligado, os pinos associados ao ADC2 deixam de ler valores analógicos
 *    corretamente. Se o seu projeto usa Wi-Fi e sensores analógicos simultaneamente, use 
 *    APENAS os pinos do ADC1 (PIN_VP, PIN_VN, PIN_D34, PIN_D35, PIN_D32, PIN_D33).
 * 
 * 2. PINOS EXCLUSIVOS DE ENTRADA:
 *    Os pinos 34, 35, 36 (VP) e 39 (VN) NÃO possuem circuito de saída (não aceitam digitalWrite)
 *    e NÃO possuem resistores internos de pull-up/pull-down.
 * 
 * 3. PINOS DE BOOTSTRAPPING (CONFIGURAÇÃO DE INICIALIZAÇÃO):
 *    Os pinos GPIO 0 (não exposto nesta placa), 2, 5, 12 e 15 são usados pelo chip para decidir
 *    se ele deve iniciar o código ou entrar em modo de gravação. Evite conectar componentes
 *    que forcem esses pinos para estados incorretos durante a inicialização (ligar o ESP32).
 */

#endif // PINOUT_H
