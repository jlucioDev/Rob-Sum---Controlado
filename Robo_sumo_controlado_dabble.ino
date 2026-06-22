// As duas linhas abaixo dizem para a biblioteca carregar APENAS o controle do Gamepad
#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE

#include <DabbleESP32.h>

// --- Pinos dos Motores (Ponte H L298N) ---
const int IN1 = 12;  // Motor Esquerdo
const int IN2 = 14;  // Motor Esquerdo
const int IN3 = 27;  // Motor Direito
const int IN4 = 26;  // Motor Direito

void setup() {
  Serial.begin(115200);
  
  // Define o nome do Bluetooth que aparecerá dentro do App Dabble
  Dabble.begin("Robo_ESP32_Dabble"); 

  // Configura os pinos dos motores como SAÍDA
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Começa parado
  parar();
}

void loop() {
  //Atualiza os dados que estão vindo do aplicativo no celular
  Dabble.processInput(); 

  if (GamePad.isUpPressed()) {
    andarFrente();
    Serial.println("frente");
  } 
  else if (GamePad.isDownPressed()) {
    andarTras();
    Serial.println("tras");
  } 
  else if (GamePad.isLeftPressed()) {
    virarEsquerda();
    Serial.println("esquerda");
  } 
  else if (GamePad.isRightPressed()) {
    virarDireita();
    Serial.println("direita");
  }
  else {
    // Se você soltar o dedo de qualquer botão, o carro para automaticamente
    parar(); 
    Serial.println("Para");
  }
}

// --- Funções de Movimentação do robo ---
void andarFrente() {
  digitalWrite(IN1, HIGH);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);  digitalWrite(IN4, LOW);
}
void andarTras() {
  digitalWrite(IN1, LOW);   digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);   digitalWrite(IN4, HIGH);
}
void virarEsquerda() {
  digitalWrite(IN1, LOW);   digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);  digitalWrite(IN4, LOW);
}
void virarDireita() {
  digitalWrite(IN1, HIGH);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);   digitalWrite(IN4, HIGH);
}
void parar() {
  digitalWrite(IN1, LOW);   digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);   digitalWrite(IN4, LOW);
}