#include <Wire.h>             // Inclui a biblioteca Wire para comunicação I2C
#include <Adafruit_GFX.h>     // Inclui a biblioteca Adafruit GFX
#include <Adafruit_SSD1306.h> // Inclui a biblioteca para o display SSD1306

#define SCREEN_WIDTH 128 // Largura do display OLED
#define SCREEN_HEIGHT 64 // Altura do display OLED
#define OLED_RESET -1    // O reset é opcional, aqui está desativado

// Cria um objeto para o display OLED
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// definição de pinos
const byte sendPin = 2;               // pino saída do Arduino (carga)
const byte sensor[] = {4, 5, 6, 7};   // pinos do sensor 4 teclas
const byte ledPin[] = {8, 9, 10, 11}; // pinos dos leds

// declarações de constantes e variáveis
const byte amostras = 5;     // número de amostras para cálculo da média
const byte sensorAmount = 4; // quantidade de sensores (ou teclas)

// variável para armazenar os valores lidos nos sensores
int valor[sensorAmount];

// constante que indica limite para ação do sensor
const byte threshold = 13;

// variável para leituras no monitor serial
unsigned long anterior = 0;

// mensagens a serem exibidas
const char* mensagens[] = {
  "Estou com fome",
  "Preciso ir ao banheiro",
  "Estou com sede",
  "Hora de dormir"
};

// setup de inicialização
void setup() {
  // define modo dos pinos
  pinMode(sendPin, OUTPUT);
  for (byte i = 0; i < sensorAmount; i++) {
    pinMode(sensor[i], INPUT);  // configura pinos dos sensores como entrada
    pinMode(ledPin[i], OUTPUT); // configura pinos dos LEDs como saída
  }

  // Inicializa a comunicação serial em 9600 bits por segundo
  Serial.begin(9600);

  // Inicializa o display OLED
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C); // Use 0x3C como endereço I2C
  display.clearDisplay();                    // Limpa o display
  display.setTextSize(2);                    // Define o tamanho do texto
  display.setTextColor(SSD1306_WHITE);       // Define a cor do texto
}

// loop infinito
void loop() {
  // Lê o valor de cada sensor (ou tecla)
  sensorCapacitivo(sensorAmount); // sensorAmount = nº de sensores ou teclas

  // Acende os LEDs de acordo com os valores lidos
  acendeLeds();

  // Imprime o valor no monitor serial
  imprimeMonitor();

  // Verifica se alguma tecla foi pressionada e exibe a mensagem correspondente
  exibeMensagem();
}

// acende LEDs com base nos valores dos sensores
void acendeLeds() {
  for (byte i = 0; i < sensorAmount; i++) {
    digitalWrite(ledPin[i], valor[i] > threshold ? HIGH : LOW);
  }
}

// imprime valor no monitor serial a cada 250 milissegundos
void imprimeMonitor() {
  unsigned long atual = millis();
  if (atual - anterior > 250) {
    Serial.print("Tecla1 = ");
    Serial.print(valor[0]);
    Serial.print(" | Tecla2 = ");
    Serial.print(valor[1]);
    Serial.print(" | Tecla3 = ");
    Serial.print(valor[2]);
    Serial.print(" | Tecla4 = ");
    Serial.println(valor[3]);
    anterior = atual;
  }
}

// exibe a mensagem correspondente a cada tecla
void exibeMensagem() {
  static bool aguardando = true; // Variável para verificar se estamos aguardando um novo comando

  for (byte i = 0; i < sensorAmount; i++) {
    if (valor[i] > threshold) {
      display.clearDisplay();        // Limpa o display
      display.setCursor(0, 0);       // Define a posição do cursor
      display.println(mensagens[i]); // Mostra a mensagem correspondente
      display.display();             // Atualiza o display
      delay(2000);                   // Espera 2 segundos

      // Após mostrar a mensagem, aguarda novo comando
      while (valor[i] > threshold) {    // Aguarda até que a tecla seja liberada
        sensorCapacitivo(sensorAmount); // Lê os sensores novamente
      }

      // Exibe "AGUARDANDO COMANDO"
      display.clearDisplay();  // Limpa o display
      display.setCursor(0, 0); // Define a posição do cursor
      display.println("AGUARDANDO COMANDO");
      display.display(); // Atualiza o display
      aguardando = true; // Muda o estado para aguardando
      break;             // Sai do loop para evitar múltiplas mensagens
    }
  }

  // Se nenhuma tecla está pressionada e estamos aguardando, mantenha a mensagem
  if (aguardando) {
    for (byte i = 0; i < sensorAmount; i++) {
      if (valor[i] > threshold) {
        aguardando = false; // Se uma tecla é pressionada, não estamos mais aguardando
        break;              // Sai do loop se qualquer tecla for pressionada
      }
    }
  }
}

/*******************************************************************************
 *
 * Rotina para rodar sensores capacitivos
 * sensorAmount = nº de sensores ou de teclas
 * amostras = número de amostras no cálculo da média dos valores lidos
 *
 *******************************************************************************/
void sensorCapacitivo(byte sensores) {
  for (byte i = 0; i < sensores; i++) {
    valor[i] = sensorToque(i);
  }
}

// Executa o número de amostras passado e retorna o valor lido
byte sensorToque(byte j) {
  unsigned long sum = 0;

  // Executa a leitura 'amostras' vezes
  for (int i = 0; i < amostras; i++) {
    unsigned long tempo = 0; // Tempo de carga do sensor

    digitalWrite(sendPin, LOW);   // Desliga a carga
    pinMode(sensor[j], OUTPUT);   // Configura o pino do sensor como saída
    digitalWrite(sensor[j], LOW); // Garante nível baixo
    delayMicroseconds(500);       // Delay para estabilidade

    pinMode(sensor[j], INPUT); // Altera para entrada

    digitalWrite(sendPin, HIGH); // Inicia a carga

    // Aguarda pino atingir nível alto (HIGH)
    while (digitalRead(sensor[j]) == LOW) {
      tempo++; // Acumula tempo para atingir nível alto
    }

    // Acumula valor para média
    sum += tempo;
  }

  // Retorna a média
  return (unsigned int)(sum / amostras);
}
