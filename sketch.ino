#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#define PINO_TEMP 4
#define LED_VERDE 18
#define LED_VERMELHO 19

OneWire oneWire(PINO_TEMP);
DallasTemperature sensorTemp(&oneWire);
Adafruit_MPU6050 mpu;

int cenario = 1;
int passo = 0;

void mostrarMenu() {
  Serial.println("\n================ CENARIOS DE TRANSPORTE HEPATICO (PE) ================");
  Serial.println("Digite o numero (0 a 8) na caixa abaixo e aperte ENTER:");
  Serial.println(" [0] Manual (mexer nos sensores com o mouse)");
  Serial.println(" [1] Recife Urbano Ideal (HR -> IMIP/HUOC: 2.2 C, sem impacto)");
  Serial.println(" [2] Tampa Mal Fechada (deriva lenta: 2.0 C -> 4.8 C sem impacto)");
  Serial.println(" [3] Abertura de Tampa / Conferencia (oscilacao 2.3 C <-> 5.3 C)");
  Serial.println(" [4] Limiar Biliar / Pouco Soro (resfriamento sutil -0.3 C)");
  Serial.println(" [5] BR-232 Interior -> Recife (calor 36 C + buracos > 2.5 G)");
  Serial.println(" [6] Helicoptero GTA/PRF + Ambulancia (vibracao continua + pouso 2.6 G)");
  Serial.println(" [7] Transito Travado Recife (temp OK 2.8 C, mas isquemia > 8h30)");
  Serial.println(" [8] Falha Combinada Silenciosa (temp 4.3 C + freada brusca 2.7 G)");
  Serial.println("======================================================================\n");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  sensorTemp.begin();
  Wire.begin(21, 22);
  mpu.begin();
  mostrarMenu();
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c >= '0' && c <= '8') {
      cenario = c - '0';
      passo = 0;
      Serial.print("\n>>> RODANDO CENARIO ");
      Serial.println(cenario);
    }
  }

  float temp = 2.2;
  float forcaG = 1.05;
  float horasTIF = 1.0;
  String nome = "";
  String motivo = "";

  switch (cenario) {
    case 0:
      sensorTemp.requestTemperatures();
      temp = sensorTemp.getTempCByIndex(0);
      {
        sensors_event_t a, g, t;
        mpu.getEvent(&a, &g, &t);
        forcaG = sqrt(a.acceleration.x*a.acceleration.x + a.acceleration.y*a.acceleration.y + a.acceleration.z*a.acceleration.z) / 9.81;
      }
      horasTIF = 1.5;
      nome = "Manual";
      break;

    case 1: // Recife ideal
      temp = 2.2 + sin(passo * 0.3) * 0.2;
      forcaG = 1.05;
      horasTIF = 0.8 + passo * 0.05;
      nome = "Recife Ideal";
      break;

    case 2: // Tampa mal fechada (deriva lenta, sem grande salto)
      temp = 2.0 + passo * 0.25;
      if (temp > 5.2) temp = 5.2;
      forcaG = 1.08;
      horasTIF = 2.0 + passo * 0.1;
      nome = "Tampa Mal Fechada";
      break;

    case 3: // Oscilação por abertura de tampa
      temp = (passo % 4 < 2) ? 2.4 : 5.3;
      forcaG = 1.15;
      horasTIF = 3.0 + passo * 0.1;
      nome = "Oscilacao de Tampa";
      break;

    case 4: // Limiar biliar (-0.3°C, sutil)
      temp = 0.6 - passo * 0.15;
      if (temp < -0.4) temp = -0.4;
      forcaG = 1.02;
      horasTIF = 1.8 + passo * 0.05;
      nome = "Contato Gelo Sutil";
      break;

    case 5: // BR-232 calor + buracos
      temp = 2.6 + passo * 0.4;
      if (temp > 6.5) temp = 6.5;
      forcaG = (passo % 3 == 0) ? 2.85 : 1.35;
      horasTIF = 3.5 + passo * 0.15;
      nome = "BR-232 Calor+Buraco";
      break;

    case 6: // Helicóptero + Ambulância
      temp = 2.9 + (passo > 5 ? (passo - 5) * 0.25 : 0.0);
      forcaG = (passo == 4) ? 2.65 : 1.55; // Vibração contínua (1.55G) + pouso (2.65G)
      horasTIF = 4.0 + passo * 0.1;
      nome = "Aereo GTA + Ambulancia";
      break;

    case 7: // Trânsito travado (temperatura boa, mas tempo > 8h)
      temp = 2.8;
      forcaG = 1.10;
      horasTIF = 7.8 + passo * 0.25;
      nome = "Retencao Transito (TIF)";
      break;

    case 8: // Falha combinada sutil (4.3°C + freada 2.7G)
      temp = 3.8 + passo * 0.15;
      if (temp > 4.6) temp = 4.6;
      forcaG = (passo == 3 || passo == 7) ? 2.70 : 1.25;
      horasTIF = 5.2 + passo * 0.1;
      nome = "Falha Combinada Sutil";
      break;
  }

  // Regras clínicas (qualquer desvio sutil já aciona alerta)
  bool erroTempBaixa = (temp < 0.5);
  bool erroTempAlta  = (temp > 4.0);
  bool erroImpacto   = (forcaG >= 2.5);
  bool erroTempo     = (horasTIF > 8.0);

  bool alerta = (erroTempBaixa || erroTempAlta || erroImpacto || erroTempo);

  digitalWrite(LED_VERDE, alerta ? LOW : HIGH);
  digitalWrite(LED_VERMELHO, alerta ? HIGH : LOW);

  if (erroTempBaixa) motivo += "[FRIO <0.5C] ";
  if (erroTempAlta)  motivo += "[CALOR >4.0C] ";
  if (erroImpacto)   motivo += "[IMPACTO >=2.5G] ";
  if (erroTempo)     motivo += "[TEMPO >8h] ";
  if (motivo == "")  motivo = "DENTRO DA META";

  Serial.print(nome); Serial.print(" | ");
  Serial.print("Temp: "); Serial.print(temp, 1); Serial.print(" C | ");
  Serial.print("G: "); Serial.print(forcaG, 2); Serial.print(" | ");
  Serial.print("TIF: "); Serial.print(horasTIF, 1); Serial.print("h -> ");
  Serial.println(motivo);

  passo++;
  delay(1500);
}