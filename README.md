# RD_mazesolver — Robiduck Labirent Çözen Robot Kartı Kütüphanesi

**`RD_mazesolver`**, Robiduck tarafından geliştirilen **Arduino Nano** ve **`TB6612FNG`** motor sürücülü Labirent Çözen (Maze Solver) robot kartının resmi Arduino kütüphanesidir.

---

## 1. Kurulum (Ekstra Board URL'si Gerekmez)

1. Arduino IDE'de **Araçlar → Kart → Arduino AVR Boards → Arduino Nano** seçin.
   - *(Yükleme sırasında `not in sync` hatası alırsanız **Araçlar → İşlemci (Processor) → ATmega328P (Old Bootloader)** seçin.)*
2. **Taslak → Library Ekle → Kütüphaneleri Yönet...** bölümünde **`RD_mazesolver`** aratıp **Kur (Install)** butonuna basın.
3. Hazır örnekler için **Dosya → Örnekler → RD_mazesolver** menüsünden:
   - **`Donanim_Test`** — Enkodersiz 4 duvar sensörü, `A7` zemin sensörü, motor ve fan testi
   - **`Labirent_Temel`** — Sol duvar takipli, bitiş çizgili enkodersiz labirent başlangıç kodu

---

## 2. Fonksiyon Referansı

```cpp
#include <RD_mazesolver.h>
MazeSolver robot; // Alternatif: RD_mazesolver robot;
```

### Motor Kontrolü (`TB6612FNG`)
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.setMotor(solHiz, sagHiz)` | Motor A (`PWMA=D10, AIN=D5-D6`) ve Motor B (`PWMB=D9, BIN=D7-D8`) hız/yön kontrolü (`-255..+255`). |
| `robot.ileri(hiz)` / `robot.geri(hiz)` | Her iki motoru ileri veya geri sürer (`0–255`). |
| `robot.solaDon(hiz)` / `robot.sagaDon(hiz)` | Kendi ekseninde sola veya sağa döndürür. |
| `robot.dur()` / `robot.fren()` | Serbest duruş veya aktif kısa devre freni. |

### Duvar Sensörleri (`A0`–`A3`), Zemin (`A7`) ve Fan (`D11`)
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.duvarOku(pin)` | `MazeSolver::SENS1`–`SENS4` (`A0`–`A3`) analog mesafe okuma (`0–1023`). |
| `robot.duvarVarMi(pin, esik, tersMantik)` | Belirtilen eşiğe göre duvar varlık kontrolü (`SFH309` pull-up yapısında yakın = düşük değer). |
| `robot.zeminOku()` | `A7` (`QRE1113GR`) zemin/bitiş sensörünü analog (`0–1023`) okur. |
| `robot.fanAyarla(guc)` / `fanDurdur()` | `D11` (`50N03` MOSFET) vakum fan hızını `0–255` PWM ile sürer. |
| `robot.ledYak()` / `ledSondur()` | Nano dahili durum LED'ini (`D13`) kontrol eder. |

### Opsiyonel Enkoder Desteği (`D3/D4` ve `D2/D12`)
Enkoder takılı değilse `enkoderBaslat()` çağrılmaz ve hiç kesme kaynağı harcanmaz. Enkoder kullanıldığında:
- `robot.enkoderBaslat()` — `INT1 (D3)` ve `INT0 (D2)` donanımsal kesmelerini başlatır.
- `robot.solEnkoder()` / `robot.sagEnkoder()` — Atomik enkoder adım sayısını (`long`) döndürür.
- `robot.enkoderSifirla()` — Sayaçları sıfırlar.

---

## 3. Donanımsal Pin Haritası (`mazesolver`)

| Donanım Bloğu | Arduino Nano Pini | Kütüphane Sabiti / Fonksiyonu | Açıklama |
| :--- | :--- | :--- | :--- |
| **Motor A (`J17`)** | `PWMA=D10`, `AIN1=D5`, `AIN2=D6` | `robot.setMotor()` | `TB6612FNG` Kanal A |
| **Motor B (`J18`)** | `PWMB=D9`, `BIN1=D7`, `BIN2=D8` | `robot.setMotor()` | `TB6612FNG` Kanal B |
| **Duvar Sensörleri (`J12–J15`)** | `A0`, `A1`, `A2`, `A3` | `MazeSolver::SENS1`–`SENS4` | 4x `SFH4550 + SFH309` (`47K` pull-up) |
| **Zemin Sensörü (`U2`)** | `A7` | `robot.zeminOku()` | `QRE1113GR` başlangıç/bitiş sensörü |
| **MPU / IMU (`J16`)** | `A4` (`SDA`), `A5` (`SCL`) | `Wire` | Standart I2C (`VCC, GND, SCL, SDA`) |
| **Fan / Vakum (`J5/J6`)** | `D11` (PWM) | `robot.fanAyarla()` | `50N03` MOSFET + `SS36` diyot (`VM`) |
| **Enkoder 1 (`J17`, Opsiyonel)** | `D3` (`INT1`), `D4` | `robot.solEnkoder()` | Quadrature enkoder (`ENC_A1`, `ENC_B1`) |
| **Enkoder 2 (`J18`, Opsiyonel)** | `D2` (`INT0`), `D12` | `robot.sagEnkoder()` | Quadrature enkoder (`ENC_A2`, `ENC_B2`) |
| **Durum LED'i** | `D13` | `robot.ledYak()` / `ledSondur()` | Nano üzeri LED |
