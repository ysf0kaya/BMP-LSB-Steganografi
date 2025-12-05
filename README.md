```markdown
# BMP LSB Steganografi Projesi
## Proje Açıklaması
Bu proje, BMP görüntü dosyalarında Least Significant Bit (LSB) steganografi yöntemini kullanarak metin mesajları gizlemek ve çıkarmak için bir C uygulamasıdır.
## Özellikler
- BMP dosyalarına mesaj gizleme (encode)
- BMP dosyalarından mesaj çıkarma (decode)
- 32-bit BMP dosya formatı desteği
- Komut satırı arayüzü
## Derleme
Projeyi derlemek için aşağıdaki komutu kullanın:
```bash
gcc -o lsb main.c bmp.c stego.c
```
## Kullanım
### Mesaj Gizleme
Bir BMP dosyasına mesaj gizlemek için aşağıdaki komut formatını kullanın:
```bash
./lsb encode <giriş_dosyası> <çıkış_dosyası> <mesaj>
```
Örnek:
```bash
./lsb encode orijinal.bmp gizli_mesaj.bmp "Bu çok gizli bir mesaj!"
```
### Mesaj Çıkarma
Bir BMP dosyasından gizli mesajı çıkarmak için aşağıdaki komut formatını kullanın:
```bash
./lsb decode <giriş_dosyası>
```
Örnek:
```bash
./lsb decode gizli_mesaj.bmp
```
## Dosya Yapısı
```
lsb_steganography/
├── main.c      # Ana program ve komut satırı arayüzü
├── bmp.h       # BMP işlemleri için başlık dosyası
├── bmp.c       # BMP dosya okuma/yazma işlevleri
├── stego.h     # Steganografi işlemleri için başlık dosyası
├── stego.c     # Mesaj gizleme ve çıkarma algoritmaları
└── Makefile    # Derleme yapılandırması (opsiyonel)
```
## Sınırlamalar
- Sadece 32-bit BMP dosyaları desteklenmektedir
- Mesaj uzunluğu, görüntünün piksel kapasitesi ile sınırlıdır
- Alpha kanalı değiştirildiğinde görüntüde bozulmalar olabilir
## Geliştirme
Proje modüler bir yapıda tasarlanmıştır:
- `bmp.*` dosyaları BMP formatı işlemlerini yönetir
- `stego.*` dosyaları steganografi algoritmalarını içerir
- `main.c` kullanıcı arayüzü ve program akışını yönetir

```
