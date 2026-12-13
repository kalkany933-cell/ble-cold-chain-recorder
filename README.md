# BLE Tabanlı İlaç ve Aşı Soğuk Zincir Takip Etiketi

## 1. Proje Konusu

Bu projede, ilaç ve aşıların saklandığı ortamlardaki sıcaklığı ölçerek Bluetooth Low Energy (BLE) üzerinden kablosuz olarak ileten bir takip etiketi geliştirilecektir.

Sistemin temel amacı, sıcaklık bilgisinin düzenli olarak ölçülmesi ve BLE aracılığıyla alıcı sisteme aktarılmasıdır.

## 2. Proje Kapsamı

Bu çalışmada yalnızca **verici (BLE etiket) tarafının** gerçekleştirilmesi hedeflenmektedir.

**Proje kapsamında gerçekleştirilecek çalışmalar:**

- DS18B20 sıcaklık sensörü ile sıcaklık ölçümü
- ESP32 mikrodenetleyici ile sensör verisinin okunması
- BLE Advertising üzerinden sıcaklık verisinin yayınlanması
- Güç tüketiminin ölçülmesi
- Ortalama akım üzerinden tahmini pil ömrünün hesaplanması

**Proje kapsamı dışında kalan çalışmalar:**

- Mobil uygulama geliştirilmesi
- Alıcı sistemin yazılımı
- Veri hafızası ve kayıt sistemi
- Ekran ve grafik arayüzü
- Bulut sistemi

## 3. Kullanılacak Donanımlar

Projede ilaç ve aşıların soğuk zincir koşullarını izlemek amacıyla aşağıdaki donanımlar kullanılacaktır:

| Donanım | Açıklama |
|---|---|
| ESP32 ESP-32S WiFi + Bluetooth Dual-Mode geliştirme kartı (30 pin) | Sıcaklık verisinin okunması ve BLE üzerinden yayınlanması |
| Su geçirmez DS18B20 dijital sıcaklık sensörü | Ortam sıcaklığının ölçülmesi |
| 4.7 kΩ pull-up direnci | OneWire veri hattının kararlı çalışmasının sağlanması |
| Breadboard | Devre bağlantılarının gerçekleştirilmesi |
| Erkek-erkek jumper kablolar | Elektriksel bağlantıların yapılması |

Sensör ile mikrodenetleyici arasındaki haberleşme **OneWire protokolü** üzerinden gerçekleştirilecektir. ESP32, DS18B20 sensöründen aldığı sıcaklık verisini işleyecek ve proje kapsamında BLE Advertising üzerinden yayınlayacaktır.


## 4. Başarı Kriterleri

| Ölçüt | Hedef |
|---|---|
| Sıcaklık ölçüm hatası | Referans termometreye göre ±1 °C veya daha az |
| Tahmini pil ömrü | En az 30 gün |

**Not:** Belirtilen değerler proje hedefidir. Gerçek ölçüm ve test sonuçları elde edildikten sonra bu hedeflerin karşılanıp karşılanmadığı doğrulanacaktır.


## 5. Sistem Blok Diyagramı

```mermaid
flowchart TD
    A["Güç Kaynağı"] --> B["ESP32 Geliştirme Kartı"]
    B -->|OneWire| C["DS18B20 Sıcaklık Sensörü"]
    C --> D["Sıcaklık Verisi"]
    D --> E["BLE Advertising"]
    E --> F["Alıcı Sistem<br/>(Proje kapsamı dışında)"]
```


## 6. Malzeme Listesi

Fiyatlar Robotistan üzerinden alınan ve %20 KDV dâhil olduğu belirtilen satın alma tutarlarıdır.

| Malzeme | Adet | Durum | Birim Fiyat (TL) | Toplam (TL) |
|---|---:|---|---:|---:|
| ESP32 ESP-32S WiFi + Bluetooth Dual-Mode geliştirme kartı (30 pin) | 1 | Elimde | 431,46 | 431,46 |
| Su geçirmez DS18B20 dijital sıcaklık sensörü | 1 | Elimde | 69,13 | 69,13 |
| 1/4 W 4.7 kΩ direnç | 50 | Elimde | 0,25 | 12,50 |
| Mikro USB kablo | 1 | Elimde | 38,89 | 38,89 |
| Erkek-erkek jumper kablo | 1 takım | Elimde | — | 0,00 |
| Breadboard | 1 | Elimde | — | 0,00 |
| Multimetre | 1 | Elimde | — | 0,00 |
| 3.7 V LiPo pil | 1 | Temin edilecek | — | — |
| Pil bağlantı kablosu / konnektörü | 1 | Temin edilecek | — | — |
| Referans termometre | 1 | Ödünç alındı | — | — |
| Akım ölçümü için uygun ölçüm cihazı | 1 | Ödünç alınacak / temin edilecek | — | — |

**Robotistan satın alma toplamı: 551,98 TL**

**Not:** Jumper kablolar, breadboard ve multimetre önceden mevcut olduğundan bunlar için yeni bir harcama yapılmamıştır. Temin edilecek veya ödünç alınacak malzemelerin fiyatları henüz belli değildir ve toplam alışveriş tutarına dâhil edilmemiştir.



## 7. BLE Veri Paketi

Sıcaklık bilgisi, çalışma süresini gösteren sayaç ve pil seviyesi BLE üzerinden yayınlanacak şekilde planlanmıştır.

| Alan | Veri Tipi | Boyut | Açıklama |
|---|---|---:|---|
| Sıcaklık | `int16` | 2 byte | Sıcaklık değeri × 100 |
| Zaman sayacı | `uint32` | 4 byte | Açılıştan itibaren geçen saniye |
| Pil seviyesi | `uint8` | 1 byte | Yaklaşık pil yüzdesi |
| **Toplam** | | **7 byte** | |

**Notlar:**

- Zaman bilgisi gerçek tarih ve saat değildir; cihaz açıldıktan sonra geçen süreyi saniye cinsinden ifade eder.
- Sıcaklık verisi 0.01 °C çözünürlükte kodlanacaktır.
- Pil yüzdesi henüz kesinleştirilmemiştir.
- Byte sıralaması (endianness), BLE reklam türü ve Manufacturer ID alıcı tarafla birlikte kesinleştirilecektir.


## 8. Ölçüm ve Test Planı

### 8.1. Sıcaklık Ölçüm Testi

- DS18B20 sensöründen sıcaklık verisi alınacaktır.
- Aynı ortamın sıcaklığı referans termometre ile ölçülecektir.
- Sensör ölçümü ile referans termometre ölçümü karşılaştırılacaktır.
- İki ölçüm arasındaki hata miktarı hesaplanacaktır.
- **Hedef:** Ölçüm farkının ±1 °C sınırları içerisinde kalmasıdır.

### 8.2. BLE Haberleşme Testi

- ESP32 üzerinden BLE Advertising başlatılacaktır.
- Sıcaklık verisinin BLE veri paketi içerisinde yayınlandığı kontrol edilecektir.
- Yayınlanan veri paketinin doğru biçimde çözümlenmesi test edilecektir.

### 8.3. Güç Tüketimi ve Pil Ömrü Testi

- Sistemin aktif çalışma akımı ölçülecektir.
- Uyku modu kullanılması durumunda uyku akımı ölçülecektir.
- BLE yayın sırasındaki akım tüketimi değerlendirilecektir.
- Farklı çalışma durumları ve süreleri dikkate alınarak ortalama akım hesaplanacaktır.
- Ortalama akım ve kullanılabilir pil kapasitesi üzerinden tahmini pil ömrü belirlenecektir.

**Pil ömrü hesaplama formülü:**

\[
\text{Pil Ömrü (gün)} =
\frac{\text{Kullanılabilir Pil Kapasitesi (mAh)}}
{\text{Ortalama Akım (mA)} \times 24}
\]

**Not:** Bu bölümde belirtilen testler proje kapsamında gerçekleştirilecek çalışmaları ifade etmektedir. Test sonuçları elde edildikçe ilgili bölümler güncellenecektir.


## 9. Proje Durumu

| Çalışma | Durum |
|---|---|
| ESP32 kartının temin edilmesi | Tamamlandı |
| DS18B20 sensörünün temin edilmesi | Tamamlandı |
| Mikro USB kablonun temin edilmesi | Tamamlandı |
| Jumper kabloların temin edilmesi | Tamamlandı |
| Breadboard temin edilmesi | Tamamlandı |
| 4.7 kΩ direncin temin edilmesi | Tamamlandı |
| Multimetrenin temin edilmesi | Tamamlandı |
| Arduino IDE kurulumu | Tamamlandı |
| ESP32 kart paketinin kurulumu | Tamamlandı |
| OneWire kütüphanesinin kurulumu | Tamamlandı |
| DallasTemperature kütüphanesinin kurulumu | Tamamlandı |
| DS18B20 sensörünün ESP32'ye bağlanması | Tamamlandı |
| Sıcaklık okuma kodunun hazırlanması | Tamamlandı |
| Kodun başarıyla derlenmesi | Tamamlandı |
| Kodun ESP32'ye yüklenmesi | Tamamlandı |
| Serial Monitor üzerinden sıcaklık verisinin alınması | Tamamlandı |
| Oda sıcaklığında ilk ölçüm testi | Tamamlandı |
  Buzlu su ortamında ilk sıcaklık ölçümü testi | Tamamlandı
| Sensör ölçümünün referans termometreyle karşılaştırılması | Tamamlandı |
| BLE Advertising uygulaması | Tamamlandı |
| BLE veri paketinin doğrulanması | Tamamlandı |
| Ortalama akım ölçümü | Beklemede |
| Pil ömrü tahmini | Beklemede |


## 10. Arduino IDE Kurulumu ve İlk Sıcaklık Ölçümü

Bu aşamada ESP32 geliştirme kartı ile DS18B20 sıcaklık sensörünün haberleşmesi sağlanmıştır.

Arduino IDE geliştirme ortamı kurulmuş, ESP32 kart paketi yüklenmiş ve sıcaklık sensörünün okunabilmesi için OneWire ve DallasTemperature kütüphaneleri kurulmuştur.

### 10.1. Donanım Bağlantısı

DS18B20 su geçirmez sıcaklık sensörü ESP32 geliştirme kartına bağlanmıştır.

Bağlantılar aşağıdaki şekilde gerçekleştirilmiştir:

| DS18B20 | ESP32 |
|---|---|
| Kırmızı kablo (VCC) | 3V3 |
| Sarı kablo (DATA) | GPIO 4 |
| Siyah kablo (GND) | GND |

Veri hattında 4.7 kΩ pull-up direnci kullanılmıştır.

Sensör ile ESP32 arasındaki haberleşme OneWire protokolü üzerinden gerçekleştirilmiştir.

### 10.2. Sıcaklık Okuma Kodunun Yüklenmesi

DS18B20 sensöründen sıcaklık verisi okumak amacıyla Arduino IDE üzerinde C++ kodu hazırlanmıştır.

Hazırlanan kodun özellikleri:

- Sensör çözünürlüğü 12 bit olarak ayarlanmıştır.
- Sıcaklık ölçümü her 1 saniyelik döngüde başlatılmaktadır.
- Ölçümün tamamlanması için 750 ms beklenmektedir.
- Sıcaklık değerleri Celsius (°C) cinsinden okunmaktadır.
- Ölçüm sonuçları Serial Monitor üzerinden görüntülenmektedir.
- Sensör bağlantısı kesildiğinde hata mesajı verilmektedir.

Kod başarıyla derlenmiş ve ESP32 geliştirme kartına yüklenmiştir.

### 10.3. İlk Sıcaklık Ölçümü Deneyleri

Kodun ESP32'ye yüklenmesinin ardından Arduino IDE Serial Monitor üzerinden sıcaklık değerleri başarıyla görüntülenmiştir.

**Deney 1 – Oda sıcaklığı ölçümü**

- Ölçülen sıcaklık: Yaklaşık 26.37–26.44 °C
- Ölçüm aralığı: Yaklaşık 1 saniye
- Sonuç: Sensör oda ortamındaki sıcaklığı başarıyla okumuştur. Ölçüm sırasında kalorifer peteğinin çalışıyor olması ortam sıcaklığını etkilemiştir.

**Deney 2 – Buzlu su sıcaklığı ölçümü**

- İlk görüntülenen değer: 0.75 °C
- Son görüntülenen değer: -0.31 °C
- Ölçüm aralığı: Yaklaşık 1 saniye
- Sonuç: Sensör buzlu su ortamındaki sıcaklık değişimine tepki vermiştir.

**Genel değerlendirme:** ESP32 ile DS18B20 arasındaki haberleşme sağlanmış ve farklı sıcaklık koşullarında ölçüm alınmıştır.

**Not:** DS18B20 sensörünün ölçüm sonuçları, referans termometre ile buzlu su ve oda sıcaklığı ortamlarında karşılaştırılmıştır. Her iki testte de en büyük mutlak ölçüm farkı 0.44 °C olarak hesaplanmış ve belirlenen ±1 °C ölçüm doğruluğu hedefi sağlanmıştır. Bu sonuçlar gerçekleştirilen test koşulları için geçerlidir.

### 10.3.1. Referans Termometre ile Karşılaştırma

| Ölçüm ortamı | Sensör ölçümleri (°C) | Sensör ortalaması (°C) | Referans ölçümü (°C) | Ortalama mutlak fark (°C) | En büyük mutlak fark (°C) |
|---|---|---:|---:|---:|---:|
| Buzlu su | 0.75, 0.50, 0.44, 0.31, 0.19 | 0.438 | 0.45 | 0.152 | 0.30 |
| Oda sıcaklığı | 26.37, 26.37, 26.37, 26.44, 26.44 | 26.404 | 26.00 | 0.398 | 0.44 |

**Açıklama:** DS18B20 sensörü ile buzlu su ve oda ortamında beşer sıcaklık ölçümü gerçekleştirilmiştir. Ölçümler, ödünç alınan referans termometre ile karşılaştırılmıştır. Buzlu su ortamında referans termometre 0.45 °C, oda sıcaklığında ise 26.00 °C değerini göstermiştir. Yapılan hesaplamalar sonucunda buzlu su ortamında ortalama mutlak fark 0.152 °C, en büyük mutlak fark 0.30 °C; oda sıcaklığında ise ortalama mutlak fark 0.398 °C, en büyük mutlak fark 0.44 °C olarak hesaplanmıştır. Her iki ortamda da ölçüm farkları ±1 °C hedef sınırı içerisinde kalmıştır.

### 10.4. Deney Görselleri ve Arduino Kaynak Kodu

### Oda Sıcaklığı Testi

![Oda Sıcaklığı](Oda_Sıcaklığı.png)

### Buzlu Su Testi

![Buzlu Su](Buzlu_Su.png)

### Arduino IDE Kod Görüntüsü

![Arduino IDE Kodu](Kod.png)


### Arduino Kaynak Kodu

DS18B20 sıcaklık sensöründen veri okumak için kullanılan Arduino kaynak kodu aşağıdaki dosyada bulunmaktadır.

[DS18B20 Sıcaklık Ölçümü Arduino Kodu](DS18B20_Sicaklik_Olcumu.ino)


### 11. Literatür Taraması ve Araştırma Boşlukları

Sharma ve arkadaşları (2022), güneş enerjili soğutma sistemlerini incelemiş ve sıcaklık ihlali oranının %5'in altında olduğunu belirtirken yüksek kurulum maliyeti ve panel bakımı sorunlarına dikkat çekmiştir. Kumar ve arkadaşları (2019) ile Namgyal ve arkadaşları (2016), saha koşullarında sıcaklık ihlallerini ve manuel izleme yöntemlerinin yetersizliklerini ele almış; Namgyal ve arkadaşları dijital veri kaydedicilerin manuel izlemeye kıyasla daha fazla ihlal tespit ettiğini bildirmiştir. Rao ve arkadaşları (2020), eVIN programını değerlendirerek sıcaklık ihlallerinde %30–55 azalma bildirirken kırsal bölgelerde mobil ağ kapsama sorunlarına dikkat çekmiştir. Bu çalışmalar, kesintisiz sıcaklık takibi, iletişim altyapısı ve enerji sürekliliğinin soğuk zincir sistemleri açısından önemli olduğunu göstermektedir. Bu projede ESP32 ve DS18B20 kullanılarak sıcaklık ölçümü yapılması, BLE üzerinden kablosuz veri yayınının gerçekleştirilmesi ve pil ömrünün değerlendirilmesi hedeflenerek dijital izleme ve düşük güç tüketimli kablosuz iletişim alanlarına katkı sunulması amaçlanmaktadır.


### 11.1. Kaynakça

1. Sharma, A. ve ark. (2022). *Güneş Enerjili Soğutma Değerlendirmesi.* Tam çalışma başlığı: ___; Yayın yeri: ___; DOI: ___.

2. Kumar, A. ve ark. (2019). *Saha Değerlendirme Taraması.* Tam çalışma başlığı: ___; Yayın yeri: ___; DOI: ___.

3. Namgyal, P. ve ark. (2016). *Karşılaştırmalı İzleme Analizi.* Tam çalışma başlığı: ___; Yayın yeri: ___; DOI: ___.

4. Rao, K. D. ve ark. (2020). *Program Değerlendirmesi (eVIN).* Tam çalışma başlığı: ___; Yayın yeri: ___; DOI: ___.

5. Kumar, R. ve ark. (2021). *Kesitsel Saha Araştırması.* Tam çalışma başlığı: ___; Yayın yeri: ___; DOI: ___.


# 12. BLE Tabanlı İlaç ve Aşı Soğuk Zincir Takip Etiketi – BLE Test ve Yayın Kayıtları

### BLE Oda Sıcaklığı Testi
![BLE Oda Sıcaklığı 1](BLE_Oda_S%C4%B1cakl%C4%B1%C4%9F%C4%B11.png)

### BLE Buzlu Su Testi
![BLE Buzlu Su 1](BLE_Buzlu_Su1.png)
![BLE Buzlu Su 2](BLE_Buzlu_Su2.png)

### nRF Connect – Oda Sıcaklığı
![nRF Connect Oda Sıcaklığı 1](nRF_Connect_Oda_S%C4%B1cakl%C4%B1%C4%9F%C4%B11.jpeg)
![nRF Connect Oda Sıcaklığı 2](nRF_Connect_Oda_S%C4%B1cakl%C4%B1%C4%9F%C4%B12.jpeg)
![nRF Connect Oda Sıcaklığı 3](nRF_Connect_Oda_S%C4%B1cakl%C4%B1%C4%9F%C4%B13.jpeg)
![nRF Connect Oda Sıcaklığı 4](nRF_Connect_Oda_S%C4%B1cakl%C4%B1%C4%9F%C4%B14.jpeg)

### nRF Connect – Buzlu Su
![nRF Connect Buzlu Su 1](nRF_Connect_Buzlu_Su1.jpeg)
![nRF Connect Buzlu Su 2](nRF_Connect_Buzlu_Su2.jpeg)
![nRF Connect Buzlu Su 3](nRF_Connect_Buzlu_Su3.jpeg)
![nRF Connect Buzlu Su 4](nRF_Connect_Buzlu_Su4.jpeg)

### BLE Yayın Kaynak Kodu
[BLE Sıcaklık Yayın Arduino Kodu](ble_sicaklik_yayin.ino)


### 12.1. Oda Sıcaklığında BLE Advertising Testi

Oda sıcaklığında ESP32 ve DS18B20 kullanılarak sıcaklık ölçümleri gerçekleştirilmiş ve elde edilen veriler BLE Advertising aracılığıyla yayınlanmıştır. Seri Monitör üzerinden 10 saniyelik aralıklarla alınan ölçümlerde sıcaklık değerinin 28.38 °C'den 28.19 °C'ye doğru değiştiği ve daha sonra kararlı hâle geldiği gözlemlenmiştir.

nRF Connect uygulamasında "SK-Etiket" isimli BLE cihazı algılanmış, reklam aralığının yaklaşık 1000 ms olduğu görülmüştür. Manufacturer Data alanındaki 7 byte veri paketi incelendiğinde sıcaklık, açılıştan itibaren geçen süre ve pil yüzdesi bilgilerinin little-endian biçiminde taşındığı doğrulanmıştır.

Örneğin, `16 0B 0A 00 00 00 00` veri paketi 28.38 °C sıcaklık, 10 saniyelik zaman sayacı ve %0 pil seviyesi bilgilerini içermektedir. Seri Monitör ve nRF Connect verilerinin birbiriyle eşleşmesi, sıcaklık ölçümünün BLE reklam paketi üzerinden kablosuz olarak iletilebildiğini göstermektedir.

Bu deney sonucunda ESP32 ve DS18B20 tabanlı vericinin oda sıcaklığındaki ölçüm ve BLE yayın işlevleri test edilmiştir. Pil yüzdesi alanı ise gerçek pil bağlantısı ve gerilim ölçümüyle henüz doğrulanmamıştır.

### 12.2. Buzlu Su Ortamında BLE Advertising Testi

Buzlu su ortamında ESP32 ve DS18B20 kullanılarak sıcaklık ölçümü gerçekleştirilmiş ve ölçüm sonuçları BLE Advertising aracılığıyla yayınlanmıştır. nRF Connect uygulamasında "SK-Etiket" isimli cihaz algılanmış, yaklaşık 1000 ms reklam aralığı gözlemlenmiştir.

Manufacturer Data alanında görüntülenen `2C 00 32 00 00 00 00` verisi incelendiğinde sıcaklık değerinin 0.44 °C, açılıştan itibaren geçen sürenin 50 saniye ve pil yüzdesinin %0 olduğu görülmüştür. Bu sonuçlar, 7 byte'lık veri paketinin BLE reklamı üzerinden telefona ulaştığını ve Seri Monitör ölçümüyle uyumlu olduğunu göstermektedir.


### 12.3. BLE Yayınının Test Edilmesi ve Veri Paketinin Doğrulanması

ESP32 üzerinde DS18B20 sensöründen alınan sıcaklık bilgisi, zaman sayacı ve pil yüzdesi 7 byte'lık veri paketi hâline getirilerek BLE Advertising yöntemiyle yayınlanmıştır. Yayın yapan cihaz, nRF Connect uygulaması üzerinden "SK-Etiket" adıyla algılanmıştır.

Veri paketinin doğrulanması için Seri Monitör çıktıları ile nRF Connect uygulamasında görüntülenen Manufacturer Data alanları karşılaştırılmıştır. Buzlu su testinde `2C 00 32 00 00 00 00` paketi çözümlendiğinde sıcaklık 0.44 °C, zaman sayacı 50 saniye ve pil seviyesi %0 olarak elde edilmiştir. Aynı anda Seri Monitör'de de 0.44 °C ölçülmüştür.

Oda sıcaklığı testinde `16 0B 0A 00 00 00 00` paketi incelendiğinde sıcaklık 28.38 °C, zaman sayacı 10 saniye ve pil seviyesi %0 olarak çözülmüştür. Bu değerler Seri Monitör çıktısıyla eşleşmiştir.

Her iki testte de sıcaklık verisinin int16 veri tipiyle, 0.01 °C çözünürlükte ve Little Endian bayt sıralamasıyla doğru şekilde taşındığı görülmüştür. Böylece DS18B20 sensöründen alınan sıcaklık bilgisinin ESP32 tarafından BLE reklam paketi aracılığıyla kablosuz olarak iletilebildiği doğrulanmıştır.

Not: Pil ölçüm girişi henüz gerçek pil gerilimiyle doğrulanmadığından paket içerisindeki %0 değeri gerçek pil doluluk oranını temsil etmemektedir.


### 13. Ölçüm Planı

**Ölçüm kriteri:** DS18B20 sıcaklık sensörünün referans termometreye göre ölçüm farkının ±1 °C veya daha az olması. Ek olarak, sıcaklık verisinin 7 byte BLE reklam paketiyle doğru aktarılması kontrol edilecektir.

**1. Sıcaklık ölçüm doğruluğu testi**

- Buzlu su ve oda sıcaklığı ortamlarında test yapılacaktır.
- Her ortamda DS18B20 ile 5 ölçüm alınacaktır.
- Aynı ortamda referans termometre değeri kaydedilecektir.
- Sensör ölçümlerinin ortalaması, referans termometre değeri ve mutlak fark hesaplanacaktır.
- En büyük mutlak farkın 1 °C veya altında olup olmadığı kontrol edilecektir.

**2. BLE veri aktarım testi**

- ESP32'nin "SK-Etiket" adıyla yayın yaptığı nRF Connect üzerinden kontrol edilecektir.
- Her iki ortamda en az bir BLE veri paketi kaydedilecektir.
- 7 byte paketin sıcaklık, zaman sayacı ve pil yüzdesi alanları çözümlenecektir.
- BLE paketindeki sıcaklık değeri Seri Monitör çıktısıyla karşılaştırılacaktır.
- Reklam aralığının yaklaşık 1000 ms olup olmadığı gözlemlenecektir.

**3. Kaydedilecek veriler**

- Ölçüm ortamı
- Sensör sıcaklık değerleri
- Referans termometre değeri
- Sensör sıcaklık ortalaması
- Ortalama ve en büyük mutlak fark
- Seri Monitör zaman sayacı
- BLE ham hexadecimal veri paketi
- BLE reklam aralığı
- Pil yüzdesi alanı

**4. Ham veri dosyaları**

  * `Oda_Sıcaklığı.png`
  * `Buzlu_Su.png`
  * `Kod.png`
  * `DS18B20_Sicaklik_Olcumu.ino`
  * `BLE_Oda_Sıcaklığı1.png`
  * `BLE_Buzlu_Su1.png`
  * `BLE_Buzlu_Su2.png`
  * `nRF_Connect_Oda_Sıcaklığı1.jpeg`
  * `nRF_Connect_Oda_Sıcaklığı2.jpeg`
  * `nRF_Connect_Oda_Sıcaklığı3.jpeg`
  * `nRF_Connect_Oda_Sıcaklığı4.jpeg`
  * `nRF_Connect_Buzlu_Su1.jpeg`
  * `nRF_Connect_Buzlu_Su2.jpeg`
  * `nRF_Connect_Buzlu_Su3.jpeg`
  * `nRF_Connect_Buzlu_Su4.jpeg`
  * `ble_sicaklik_yayin.ino`
 
 
**5. Değerlendirme**

Sıcaklık ölçümünde en büyük mutlak farkın ±1 °C hedef sınırını aşmaması başarı kriteri olarak kabul edilecektir. BLE testinde ise gönderilen sıcaklık ve zaman bilgilerinin Seri Monitör verileriyle eşleşmesi beklenecektir.


## 14. Bulgular Tablo

### Sıcaklık Ölçüm Sonuçları

| Ölçüm Ortamı | Ölçüm Sayısı | DS18B20 Ortalama (°C) | Standart Sapma (°C) | Referans Termometre (°C) | Ortalama Mutlak Fark (°C) | Maksimum Mutlak Fark (°C) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Buzlu su | 5 | 0,438 | 0,212 | 0,45 | 0,152 | 0,30 |
| Oda sıcaklığı | 5 | 26,404 | 0,039 | 26,00 | 0,398 | 0,44 |

### Başarı Kriterlerinin Değerlendirilmesi

| Başarı Ölçütü | Hedef | Elde Edilen Sonuç | Durum |
| --- | --- | --- | --- |
| Sıcaklık ölçüm hatası | Referans termometreye göre ±1 °C veya daha az | Buzlu su: maksimum 0,30 °C; oda sıcaklığı: maksimum 0,44 °C | Hedef sağlandı |
| Tahmini pil ömrü | En az 30 gün | Henüz ölçülmedi | Değerlendirme bekliyor |

### BLE Veri Paketi Test Sonuçları

| Test Ortamı | Örnek Sıcaklık | Zaman Sayacı | Pil Seviyesi | Sıcaklık Verisinin Paket İçindeki Karşılığı |
| --- | ---: | ---: | ---: | --- |
| Buzlu su | 0,44 °C | 50 saniye | %0 | `2C 00` |
| Oda sıcaklığı | 28,38 °C | 10 saniye | %0 | `16 0B` |

BLE paketindeki sıcaklık ve zaman sayacı değerleri, Seri Monitör çıktılarıyla karşılaştırılmış ve uyumlu olduğu görülmüştür. Pil seviyesi alanında görülen %0 değeri, gerçek pil seviyesi olarak doğrulanmamıştır.

### 14.1. Bulgular Yorum

ESP32 geliştirme kartı ve DS18B20 sıcaklık sensörü kullanılarak buzlu su ve oda sıcaklığı ortamlarında beşer ölçüm gerçekleştirilmiştir. Buzlu su ortamında sensör ölçümlerinin ortalaması 0.438 °C, örneklem standart sapması 0.212 °C; oda sıcaklığında ise ortalama 26.404 °C ve standart sapma 0.039 °C olarak hesaplanmıştır. Referans termometre ile yapılan karşılaştırmada ortalama mutlak fark buzlu su ortamında 0.152 °C, oda sıcaklığında 0.398 °C olarak bulunmuştur. En büyük mutlak farklar sırasıyla 0.30 °C ve 0.44 °C olup her iki ortamda da belirlenen ±1 °C başarı kriterinin altında kalmıştır. Ayrıca BLE Advertising testlerinde sıcaklık ve zaman sayacı bilgilerinin 7 byte veri paketiyle nRF Connect uygulamasına aktarılabildiği ve incelenen örneklerde Seri Monitör değerleriyle eşleştiği görülmüştür.


### 15. Sonraki Çalışmalar

- Sistemin güç tüketiminin ölçülmesi.
- Ortalama akım üzerinden pil ömrünün tahmin edilmesi.


### 16. Bitirme Projesi1 Raporu

[Yusuf_Kalkan_233204022_Bitirme_Projesi1_Raporu.pdf](Yusuf_Kalkan_233204022_Bitirme_Projesi1_Raporu.pdf)


### 17. Bitirme Projesi1 Posteri

[233204022_Yusuf_Kalkan_Bitirme_Projesi1_Posteri.pdf](233204022_Yusuf_Kalkan_Bitirme_Projesi1_Posteri.pdf)


### 17.1. Bitirme Projesi1 Posteri (Güncel)

[233204022_Yusuf_Kalkan_Bitirme_Projesi1_Poster_Güncel.pdf](233204022_Yusuf_Kalkan_Bitirme_Projesi1_Poster_Güncel.pdf)


### 18. TÜBİTAK 2242 Başvuru Dosyası

[233204022_Yusuf_Kalkan_Bitirme_Projesi1_TÜBİTAK2242_Başvuru_Dosyası.pdf](233204022_Yusuf_Kalkan_Bitirme_Projesi1_TÜBİTAK2242_Başvuru_Dosyası.pdf)
