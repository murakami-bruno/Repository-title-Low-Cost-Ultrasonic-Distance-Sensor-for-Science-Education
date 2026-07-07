// Pinos do sensor ultrassônico
const int trigPin = 12;
const int echoPin = 13;

// Pinos dos LEDs
const int led1 = 3;  // 0 a 25 cm
const int led2 = 5;  // 25 a 50 cm
const int led3 = 6;  // 50 a 75 cm
const int led4 = 9;  // 75 a 100 cm

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
}

void loop() {
  long duracao;
  float distancia;

  // Envia pulso para o sensor ultrassônico
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Mede o tempo de retorno do pulso
  // Timeout de 60000 us evita travamentos caso não haja eco
  duracao = pulseIn(echoPin, HIGH, 60000);

  // Se não houver leitura válida
  if (duracao == 0) {
    Serial.println("Sem leitura do sensor.");

    analogWrite(led1, 0);
    analogWrite(led2, 0);
    analogWrite(led3, 0);
    analogWrite(led4, 0);

    delay(100);
    return;
  }

  // Calcula distância em cm
  distancia = duracao * 0.0340 / 2; // Como distancia = tempo * velocidade do som / 2

  // Mostra dados no monitor serial
  if (distancia > 100) {
    Serial.println("Distância acima de 100 cm.");
  } else {
    Serial.print("Distância: ");
    Serial.print(distancia);
    Serial.print(" cm / ");

    Serial.print("Duração: ");
    Serial.print(duracao);
    Serial.println(" us");
  }

  int brilho1 = 0;
  int brilho2 = 0;
  int brilho3 = 0;
  int brilho4 = 0;

  // LED1: 0 a 25 cm
  if (distancia <= 25) {
    brilho1 = map(distancia, 0, 25, 0, 255);
  } else {
    brilho1 = 255;
  }

  // LED2: 25 a 50 cm
  if (distancia > 25 && distancia <= 50) {
    brilho2 = map(distancia, 25, 50, 30, 255);
  } else if (distancia > 50) {
    brilho2 = 255;
  }

  // LED3: 50 a 75 cm
  if (distancia > 50 && distancia <= 75) {
    brilho3 = map(distancia, 50, 75, 30, 255);
  } else if (distancia > 75) {
    brilho3 = 255;
  }

  // LED4: 75 a 100 cm
  if (distancia > 75 && distancia <= 100) {
    brilho4 = map(distancia, 75, 100, 30, 255);
  } else if (distancia > 100) {
    brilho4 = 255;
  }

  // Limita os valores entre 0 e 255
  brilho1 = constrain(brilho1, 0, 255);
  brilho2 = constrain(brilho2, 0, 255);
  brilho3 = constrain(brilho3, 0, 255);
  brilho4 = constrain(brilho4, 0, 255);

  // Envia PWM para os LEDs
  analogWrite(led1, brilho1);
  analogWrite(led2, brilho2);
  analogWrite(led3, brilho3);
  analogWrite(led4, brilho4);

  delay(100);
}
