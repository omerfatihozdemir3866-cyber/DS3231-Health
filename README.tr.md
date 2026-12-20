# DS3231Health

[English](README.md) · [Üretici belgesi](https://www.analog.com/media/en/technical-documentation/data-sheets/DS3231.pdf) · [Örnek kod](examples/QuickStart/QuickStart.ino)

Çip sıcaklığını, yaşlanma ayarını, osilatör durma ve alarm bayraklarını okur. Alarm bayraklarını silmez. Sıcaklık oda ölçümü için kullanılmamalıdır. Başarılı örneklerin en düşük ve en yüksek değerlerini bellekte tutar.

**Deneysel 0.1.0.** Yazmaçlar yazılımla taklit edildi. Fiziksel DS3231 testi henüz yapılmadı.

## Kurulum ve kullanım

1. Arduino IDE'de ESP32 kart paketinin 3.x sürümünü kullan. [ZIP dosyasını](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/archive/refs/tags/v0.1.0.zip) indir ve Taslak → Kütüphane Ekle → .ZIP Kütüphanesi Ekle adımlarını izle.
2. DS3231 modelini kart üzerindeki işaretten doğrula. Tek başına 0x68 adresi yeterli değildir. SDA, SCL, ortak GND, güç ve sinyal seviyelerini modülün belgesine göre kontrol et. ESP32 sinyal uçlarına doğrudan 5 V bağlama.
3. QuickStart örneğini aç. Seri monitörde 115200 baud seç. Dönüş değerlerini kontrol et.

NTP ile saat eşitleme için aynı modülde [Universal RTC NTP Sync](https://github.com/omerfatihozdemir3866-cyber/Universal-RTC-NTP-Sync) kullanabilirsin. Bu kütüphane bağımsız çalışır.
