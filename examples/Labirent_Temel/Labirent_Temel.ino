// ---------------------------------------------------------
// RD_MAZESOLVER - ENKODERSIZ TEMEL LABIRENT TAKIP ORNEGI
// Sol el kurali + oransal duvar ortalamasi (SFH4550/SFH309)
// Not: SFH309 fototransistor 47K pull-up ile bagli oldugu icin
//      duvar yaklastikca analog deger DUSER (esik degerini
//      Donanim_Test ile olcup guncelleyin).
// ---------------------------------------------------------

#include <RD_mazesolver.h>

MazeSolver robot;

// --- SENSOR ESLEME VE ESIKLER ---
// Donaniminiza gore hangi sensorun sol/on/sag oldugunu duzenleyin:
const uint8_t SOL_SENS    = MazeSolver::SENS1; // A0
const uint8_t ON_SOL_SENS = MazeSolver::SENS2; // A1
const uint8_t ON_SAG_SENS = MazeSolver::SENS3; // A2
const uint8_t SAG_SENS    = MazeSolver::SENS4; // A3

const uint16_t DUVAR_ESIK = 550; // Bu degerin altinda duvar var kabul edilir
const uint16_t HEDEF_SOL  = 350; // Sol duvara ideal mesafe analog degeri
const uint16_t BITIS_ESIK = 300; // A7 zemin sensoru bitis cizgisi esigi

int temelHiz = 120;
float Kp = 0.25;

void setup() {
  robot.begin();
  robot.ledYak();
  delay(1500); // Piste yerlestirme suresi
  robot.ledSondur();
}

void loop() {
  // 1. Bitis cizgisi kontrolu (A7 - QRE1113GR)
  if (robot.zeminOku() < BITIS_ESIK) {
    robot.fren();
    robot.ledYak();
    while (true) {
      delay(100);
    }
  }

  // 2. Duvar sensorlerini oku
  uint16_t solDeger   = robot.duvarOku(SOL_SENS);
  uint16_t sagDeger   = robot.duvarOku(SAG_SENS);
  bool solDuvar       = (solDeger < DUVAR_ESIK);
  bool sagDuvar       = (sagDeger < DUVAR_ESIK);
  bool onDuvar        = (robot.duvarOku(ON_SOL_SENS) < DUVAR_ESIK) ||
                        (robot.duvarOku(ON_SAG_SENS) < DUVAR_ESIK);

  // 3. Sol el kurali karar mekanizmasi
  if (!solDuvar) {
    // Sol aciksa sola don
    robot.setMotor(50, 140);
    delay(120);
  } else if (onDuvar) {
    // On kapaliysa saga (veya ikisi de kapaliysa geri) don
    robot.fren();
    delay(60);
    if (!sagDuvar) {
      robot.sagaDon(130);
      delay(220);
    } else {
      // Cikmaz sokak: 180 derece don
      robot.sagaDon(130);
      delay(440);
    }
    robot.fren();
    delay(50);
  } else {
    // Sol duvar var ve on acik: Sol duvara sabit mesafede duz ilerle
    int hata = (int)solDeger - (int)HEDEF_SOL;
    int duzeltme = (int)(hata * Kp);

    int solHiz = constrain(temelHiz - duzeltme, -255, 255);
    int sagHiz = constrain(temelHiz + duzeltme, -255, 255);
    robot.setMotor(solHiz, sagHiz);
  }
}
