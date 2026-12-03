// ---------------------------------------------------------
// RD_MAZESOLVER - ENKODERSIZ DONANIM TANI VE TEST KODU
// ---------------------------------------------------------

#include <RD_mazesolver.h>

MazeSolver robot;

unsigned long sonYazdirma = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("========================================");
  Serial.println("--- RD_MAZESOLVER DONANIM TESTI ---");
  Serial.println("========================================");

  robot.begin();

  Serial.println("Seri Port'tan komut gonderebilirsiniz:");
  Serial.println("  'm' -> Motor testi (M1, M2, Geri, Fren)");
  Serial.println("  'f' -> Fan / MOSFET (D11) PWM testi");
  Serial.println("----------------------------------------");
}

void loop() {
  if (Serial.available()) {
    char komut = Serial.read();
    if (komut == 'm' || komut == 'M') {
      motorTesti();
    } else if (komut == 'f' || komut == 'F') {
      fanTesti();
    }
  }

  if (millis() - sonYazdirma > 400) {
    sonYazdirma = millis();

    static bool ledDurum = false;
    ledDurum = !ledDurum;
    if (ledDurum) robot.ledYak();
    else robot.ledSondur();

    uint16_t s1    = robot.duvarOku(MazeSolver::SENS1); // A0
    uint16_t s2    = robot.duvarOku(MazeSolver::SENS2); // A1
    uint16_t s3    = robot.duvarOku(MazeSolver::SENS3); // A2
    uint16_t s4    = robot.duvarOku(MazeSolver::SENS4); // A3
    uint16_t zemin = robot.zeminOku();                  // A7 (QRE1113GR)

    Serial.print("DUVAR(A0,A1,A2,A3): ");
    Serial.print(s1); Serial.print(" | ");
    Serial.print(s2); Serial.print(" | ");
    Serial.print(s3); Serial.print(" | ");
    Serial.print(s4);
    Serial.print(" || ZEMIN(A7): ");
    Serial.println(zemin);
  }
}

void motorTesti() {
  Serial.println("\n*** MOTOR TESTI BASLADI ***");

  Serial.println("-> Motor A (PWMA=D10, AIN=D5-D6) ILERI");
  robot.setMotor(140, 0);
  delay(1500);
  robot.dur();
  delay(400);

  Serial.println("-> Motor B (PWMB=D9, BIN=D7-D8) ILERI");
  robot.setMotor(0, 140);
  delay(1500);
  robot.dur();
  delay(400);

  Serial.println("-> Cift Motor GERI");
  robot.setMotor(-120, -120);
  delay(1500);

  Serial.println("-> AKTIF FREN");
  robot.fren();
  delay(500);

  robot.dur();
  Serial.println("*** MOTOR TESTI TAMAMLANDI ***\n");
}

void fanTesti() {
  Serial.println("\n*** FAN / MOSFET (D11) TESTI ***");
  Serial.println("-> Fan %30");
  robot.fanAyarla(80);
  delay(1500);

  Serial.println("-> Fan %60");
  robot.fanAyarla(150);
  delay(1500);

  robot.fanDurdur();
  Serial.println("*** FAN TESTI TAMAMLANDI ***\n");
}
