#ifndef RD_MAZESOLVER_H
#define RD_MAZESOLVER_H

#include <Arduino.h>

class MazeSolver {
  public:
    MazeSolver();

    // Tüm temel donanım pinlerini başlatır (motorlar, sensörler, fan, LED)
    // Not: Enkoder kesmeleri yalnızca enkoderBaslat() çağrıldığında aktif edilir
    void begin();

    // Motor kontrolü (-255 ile +255 arası, PID uyumlu — TB6612FNG)
    // Motor A (PWMA=D10, AIN1=D5, AIN2=D6) | Motor B (PWMB=D9, BIN1=D7, BIN2=D8)
    void setMotor(int solHiz, int sagHiz);
    void ileri(uint8_t hiz);
    void geri(uint8_t hiz);
    void solaDon(uint8_t hiz);
    void sagaDon(uint8_t hiz);
    void dur();   // Serbest duruş
    void fren();  // Aktif kısa devre freni

    // 4x IR Duvar / Mesafe sensörü (A0 - A3, SFH4550 + SFH309)
    uint16_t duvarOku(uint8_t pin);          // Analog okuma (0..1023)
    bool duvarVarMi(uint8_t pin, uint16_t esik = 500, bool tersMantik = false);

    // Zemin / Bitiş sensörü (A7 - QRE1113GR)
    uint16_t zeminOku();

    // Fan / Vakum çıkışı (D11 PWM - 50N03 MOSFET)
    void fanAyarla(uint8_t guc);
    void fanDurdur();

    // Opsiyonel donanımsal kesmeli enkoder desteği (D3/D4 ve D2/D12)
    void enkoderBaslat();
    long solEnkoder();
    long sagEnkoder();
    void enkoderSifirla();

    // Nano dahili durum LED'i (D13)
    void ledYak();
    void ledSondur();

    // Donanım pin sabitleri (mazesolver.kicad_sch şematiğine göre)
    static const uint8_t SENS1 = A0;     // J12 SENS1
    static const uint8_t SENS2 = A1;     // J13 SENS2
    static const uint8_t SENS3 = A2;     // J14 SENS3
    static const uint8_t SENS4 = A3;     // J15 SENS4
    static const uint8_t ZEMIN_PIN = A7; // U2 QRE1113GR

    static const uint8_t FAN_PIN = 11;   // D11 (50N03 MOSFET PWM)
    static const uint8_t ENC_A1  = 3;    // D3  (J17 Enkoder 1 - INT1)
    static const uint8_t ENC_B1  = 4;    // D4  (J17 Enkoder 1)
    static const uint8_t ENC_A2  = 2;    // D2  (J18 Enkoder 2 - INT0)
    static const uint8_t ENC_B2  = 12;   // D12 (J18 Enkoder 2)

  private:
    // TB6612FNG Motor Pinleri
    const uint8_t _pwma = 10;
    const uint8_t _ain1 = 5;
    const uint8_t _ain2 = 6;

    const uint8_t _pwmb = 9;
    const uint8_t _bin1 = 7;
    const uint8_t _bin2 = 8;

    const uint8_t _led = 13;

    static volatile long _enc1Sayac;
    static volatile long _enc2Sayac;
    static void _isrEnc1();
    static void _isrEnc2();

    void motorSur(uint8_t pinPWM, uint8_t pinIN1, uint8_t pinIN2, int hiz);
};

// Kütüphane adıyla da nesne tanımlayabilmek için takma ad
typedef MazeSolver RD_mazesolver;

#endif
