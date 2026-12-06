// ============================================================
// ESP32 + DS18B20 -> BLE reklam (advertising) paketi
// ESP32 Arduino cekirdegi 4.x (yeni BLE.h kutuphanesi) icindir.
// Paket (7 byte, little-endian):
//   [0..1] int16  sicaklik x100
//   [2..5] uint32 acilistan beri gecen saniye
//   [6]    uint8  yaklasik pil yuzdesi
// ============================================================

// --- 1) Kutuphaneler -----------------------------------------
// OneWire/DallasTemperature: DS18B20 okuma.
// BLE.h: ESP32 cekirdek 4.x ile gelen BLE kutuphanesi (ayrica kurulum gerekmez).
#include <OneWire.h>
#include <DallasTemperature.h>
#include <BLE.h>

// --- 2) Ayarlar ----------------------------------------------
// Pin ve zamanlama ayarlari tek yerde; denemelerde sadece burayi degistir.
#define ONE_WIRE_PIN        4      // DS18B20 DATA bacagi
#define BATARYA_PIN         34     // Pil gerilimi (bolucu uzerinden) ADC girisi
#define BATARYA_BOLUCU      2.0f   // 2 esit direncli bolucu icin 2 (yoksa 1 yap)
#define PIL_MIN_MV          3300   // %0 kabul edilen gerilim (mV)
#define PIL_MAX_MV          4200   // %100 kabul edilen gerilim (mV)

#define OLCUM_ARALIGI_SN    10     // Iki olcum arasi sure (sn)
#define ADV_ARALIGI_MS      1000   // BLE reklam araligi (ms)
#define DEEP_SLEEP_KULLAN   0      // 0: surekli yayin, 1: derin uyku
#define YAYIN_SURESI_MS     2000   // Derin uyku modunda uyanik kalip yayin yapma suresi

#define SIRKET_KIMLIGI      0xFFFF // Test/gelistirme amacli kimlik
#define CIHAZ_ADI           "SK-Etiket"

// --- 3) Nesneler ve degiskenler -------------------------------
OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature sensors(&oneWire);

// Derin uykuda RAM silinir; sayac RTC belleginde tutulur.
RTC_DATA_ATTR uint32_t rtcSaniye = 0;

// --- 4) Yardimci: zaman sayaci --------------------------------
// Onceki uyku turlarindan biriken sure + bu turda gecen sure.
uint32_t zamanSayaci() {
  return rtcSaniye + (millis() / 1000);
}

// --- 5) Yardimci: pil yuzdesi ---------------------------------
// ADC mV degerini bolucu oranina gore pil gerilimine cevirir,
// MIN-MAX arasinda dogrusal yuzdeye esler (yaklasik deger).
uint8_t pilYuzde() {
  float mv = analogReadMilliVolts(BATARYA_PIN) * BATARYA_BOLUCU;
  float yuzde = (mv - PIL_MIN_MV) * 100.0f / (PIL_MAX_MV - PIL_MIN_MV);
  return (uint8_t)constrain((int)lroundf(yuzde), 0, 100);
}

// --- 6) Olcum + paket olusturma -------------------------------
// Sicakligi okur, 7 byte'lik paketi hazirlar, reklam verisine yazar.
void paketiGuncelle() {
  sensors.requestTemperatures();
  float t = sensors.getTempCByIndex(0);

  // Sensor yoksa INT16_MIN (-32768) gonderilir (hata isareti).
  int16_t sicaklik = (t == DEVICE_DISCONNECTED_C) ? INT16_MIN
                                                  : (int16_t)lroundf(t * 100.0f);
  uint32_t sayac = zamanSayaci();
  uint8_t pil = pilYuzde();

  // ESP32 little-endian oldugu icin memcpy dogrudan sozlesmeye uyar.
  uint8_t paket[7];
  memcpy(&paket[0], &sicaklik, 2);
  memcpy(&paket[2], &sayac, 4);
  paket[6] = pil;

  // Reklam verisi: cihaz adi + uretici verisi (sirket kimligi + 7 byte paket)
  BLEAdvertisementData veri;
  veri.setName(CIHAZ_ADI);
  veri.setManufacturerData(SIRKET_KIMLIGI, paket, sizeof(paket));

  BLEAdvertising adv = BLE.getAdvertising();
  adv.stop();
  adv.setAdvertisementData(veri);
  adv.start();

  Serial.printf("T=%.2f C | sayac=%u s | pil=%%%u | hex:", t, (unsigned)sayac, (unsigned)pil);
  for (int i = 0; i < 7; i++) Serial.printf(" %02X", paket[i]);
  Serial.println();
}

// --- 7) Kurulum -----------------------------------------------
void setup() {
  Serial.begin(115200);
  sensors.begin();

  // BLE'yi baslat; hata olursa nedenini yazdir.
  BTStatus durum = BLE.begin(CIHAZ_ADI);
  if (!durum) {
    Serial.printf("BLE baslatilamadi: %s\n", durum.toString());
    return;
  }

  // Baglanti kabul etmeyen (sadece yayin yapan) reklam, sabit aralikla.
  BLEAdvertising adv = BLE.getAdvertising();
  adv.setType(BLEAdvType::NonConnectable);
  adv.setInterval(ADV_ARALIGI_MS, ADV_ARALIGI_MS);

#if DEEP_SLEEP_KULLAN
  // Derin uyku modu: uyan -> olc -> kisa sure yayinla -> uyu
  paketiGuncelle();
  delay(YAYIN_SURESI_MS);
  adv.stop();
  rtcSaniye = zamanSayaci() + OLCUM_ARALIGI_SN;   // uyku suresini sayaca ekle
  esp_sleep_enable_timer_wakeup((uint64_t)OLCUM_ARALIGI_SN * 1000000ULL);
  esp_deep_sleep_start();
#endif
}

// --- 8) Ana dongu (sadece surekli yayin modunda calisir) --------
void loop() {
  paketiGuncelle();
  delay(OLCUM_ARALIGI_SN * 1000UL);
}
