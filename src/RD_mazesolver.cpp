#include "RD_mazesolver.h"

volatile long MazeSolver::_enc1Sayac = 0;
volatile long MazeSolver::_enc2Sayac = 0;

MazeSolver::MazeSolver() {
}

void MazeSolver::begin() {
  pinMode(_pwma, OUTPUT);
  pinMode(_ain1, OUTPUT);
  pinMode(_ain2, OUTPUT);

  pinMode(_pwmb, OUTPUT);
  pinMode(_bin1, OUTPUT);
  pinMode(_bin2, OUTPUT);

  pinMode(FAN_PIN, OUTPUT);
  fanDurdur();

  pinMode(_led, OUTPUT);
  digitalWrite(_led, LOW);

  dur();
}

// ==========================================
// MOTOR KONTROLÜ (TB6612FNG)
// ==========================================
void MazeSolver::motorSur(uint8_t pinPWM, uint8_t pinIN1, uint8_t pinIN2, int hiz) {
  if (hiz > 255) hiz = 255;
  if (hiz < -255) hiz = -255;

  if (hiz > 0) {
    digitalWrite(pinIN1, HIGH);
    digitalWrite(pinIN2, LOW);
    analogWrite(pinPWM, hiz);
  } else if (hiz < 0) {
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, HIGH);
    analogWrite(pinPWM, -hiz);
  } else {
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, LOW);
    analogWrite(pinPWM, 0);
  }
}

void MazeSolver::setMotor(int solHiz, int sagHiz) {
  motorSur(_pwma, _ain1, _ain2, solHiz);
  motorSur(_pwmb, _bin1, _bin2, sagHiz);
}

void MazeSolver::ileri(uint8_t hiz)   { setMotor(hiz, hiz); }
void MazeSolver::geri(uint8_t hiz)    { setMotor(-hiz, -hiz); }
void MazeSolver::solaDon(uint8_t hiz) { setMotor(-hiz, hiz); }
void MazeSolver::sagaDon(uint8_t hiz) { setMotor(hiz, -hiz); }

void MazeSolver::dur() {
  digitalWrite(_ain1, LOW);
  digitalWrite(_ain2, LOW);
  analogWrite(_pwma, 0);

  digitalWrite(_bin1, LOW);
  digitalWrite(_bin2, LOW);
  analogWrite(_pwmb, 0);
}

void MazeSolver::fren() {
  digitalWrite(_ain1, HIGH);
  digitalWrite(_ain2, HIGH);
  analogWrite(_pwma, 255);

  digitalWrite(_bin1, HIGH);
  digitalWrite(_bin2, HIGH);
  analogWrite(_pwmb, 255);
}

// ==========================================
// DUVAR VE ZEMİN SENSÖRLERİ
// ==========================================
uint16_t MazeSolver::duvarOku(uint8_t pin) {
  return analogRead(pin);
}

bool MazeSolver::duvarVarMi(uint8_t pin, uint16_t esik, bool tersMantik) {
  uint16_t deger = analogRead(pin);
  return tersMantik ? (deger > esik) : (deger < esik);
}

uint16_t MazeSolver::zeminOku() {
  return analogRead(ZEMIN_PIN);
}

// ==========================================
// FAN / VAKUM ÇIKIŞI (D11 PWM)
// ==========================================
void MazeSolver::fanAyarla(uint8_t guc) {
  analogWrite(FAN_PIN, guc);
}

void MazeSolver::fanDurdur() {
  analogWrite(FAN_PIN, 0);
  digitalWrite(FAN_PIN, LOW);
}

// ==========================================
// OPSİYONEL ENKODERLER (INT1: D3, INT0: D2)
// ==========================================
void MazeSolver::_isrEnc1() {
  if (digitalRead(ENC_B1) == HIGH) _enc1Sayac++;
  else _enc1Sayac--;
}

void MazeSolver::_isrEnc2() {
  if (digitalRead(ENC_B2) == HIGH) _enc2Sayac++;
  else _enc2Sayac--;
}

void MazeSolver::enkoderBaslat() {
  pinMode(ENC_A1, INPUT_PULLUP);
  pinMode(ENC_B1, INPUT_PULLUP);
  pinMode(ENC_A2, INPUT_PULLUP);
  pinMode(ENC_B2, INPUT_PULLUP);

  enkoderSifirla();
  attachInterrupt(digitalPinToInterrupt(ENC_A1), _isrEnc1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_A2), _isrEnc2, RISING);
}

long MazeSolver::solEnkoder() {
  noInterrupts();
  long deger = _enc1Sayac;
  interrupts();
  return deger;
}

long MazeSolver::sagEnkoder() {
  noInterrupts();
  long deger = _enc2Sayac;
  interrupts();
  return deger;
}

void MazeSolver::enkoderSifirla() {
  noInterrupts();
  _enc1Sayac = 0;
  _enc2Sayac = 0;
  interrupts();
}

// ==========================================
// DURUM LED'İ
// ==========================================
void MazeSolver::ledYak()    { digitalWrite(_led, HIGH); }
void MazeSolver::ledSondur() { digitalWrite(_led, LOW); }
