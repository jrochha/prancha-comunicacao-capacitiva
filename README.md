# Prancha de Comunicação com Sensor Capacitivo

Prancha de comunicação alternativa com quatro teclas sensíveis ao toque. Cada toque mostra uma frase num display OLED, para ajudar pessoas com dificuldade de fala a expressar necessidades básicas.

Projeto de tecnologia assistiva desenvolvido no contexto da educação inclusiva.

## Como funciona

Cada tecla corresponde a uma mensagem:

| Tecla | Mensagem no display |
| --- | --- |
| 1 | Estou com fome |
| 2 | Preciso ir ao banheiro |
| 3 | Estou com sede |
| 4 | Hora de dormir |

Ao tocar, o LED da tecla acende e a frase aparece no display. Quando a tecla é solta, a tela volta para "AGUARDANDO COMANDO". As mensagens ficam num vetor no início do código e podem ser trocadas conforme a necessidade de cada estudante.

## Sensor capacitivo sem módulo pronto

As teclas não usam um módulo de toque comercial. O sensor é feito com o próprio Arduino: um pino carrega a placa de toque e o código mede quanto tempo ela leva para atingir nível alto. O toque do dedo aumenta esse tempo. Cada leitura é a média de 5 amostras, o que deixa o sensor mais estável.

## Componentes e ligações

| Componente | Pino |
| --- | --- |
| Pino de carga das teclas | D2 |
| 4 teclas capacitivas | D4, D5, D6, D7 |
| 4 LEDs indicadores | D8, D9, D10, D11 |
| Display OLED SSD1306 128×64 (I2C, endereço 0x3C) | SDA / SCL |

Bibliotecas: `Adafruit GFX` e `Adafruit SSD1306`.

## Ajustes

O limiar de toque (`threshold`) depende do tamanho das placas e do resistor usado; os valores de cada tecla aparecem no Monitor Serial para facilitar a calibração.

## Autor

Thiago José da Rocha · [LinkedIn](https://www.linkedin.com/in/thiago-rocha-14a917125)
