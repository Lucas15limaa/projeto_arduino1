// Pinos do sensor e do buzzer
const int trigPin = 7;   // TRIG do HC-SR04
const int echoPin = 6;   // ECHO do HC-SR04
const int buzzer  = 8;   // Pino do buzzer

// Variáveis auxiliares
long duracao;
int distancia;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  Serial.begin(9600);
  Serial.println("Sensor ultrassônico iniciado...");
}

void loop() {
  // Garante que o TRIG comece em LOW
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Envia pulso de 10 microssegundos no TRIG
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Mede o tempo de ida e volta do som
  duracao = pulseIn(echoPin, HIGH);

  // Converte tempo em distância (cm)
  distancia = duracao * 0.034 / 2;

  // Exibe no monitor serial
  Serial.print("Distância: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Se estiver a 30 cm ou menos, apita
  if (distancia <= 30 && distancia > 0) {
    digitalWrite(buzzer, HIGH); // Liga o buzzer
  } else {
    digitalWrite(buzzer, LOW);  // Desliga o buzzer
  }

  delay(200); // Mede a cada 0,2 segundos
}
