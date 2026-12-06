<p align="center"><img src="kurulum/art/simge.png" width="128" alt="Türkçe Yama simgesi"></p>

# Corner Cutters Türkçe Yama

[Corner Cutters](https://store.steampowered.com/search/?term=Corner%20Cutters) için gayriresmî Türkçe dil yaması (hayran çevirisi).

Menüler, HUD, kariyer modu, çok oyunculu odalar, sürüş okulu ve takım patronu Bud'ın telsiz konuşmaları dahil **4.866 metin** Türkçeye çevrildi.

<p align="center"><a href="https://github.com/M0SAD/cornercuttersturkce/releases/latest/download/CornerCutters_Turkce_Yama_Kurulum.exe"><b>⬇ Türkçe Yamayı İndir (Windows kurulumu)</b></a></p>

## Ekran görüntüleri

<p align="center">
  <img src="ekran-goruntuleri/ana-menu.jpg" width="49%" alt="Ana menü">
  <img src="ekran-goruntuleri/yaris-ayarlari.jpg" width="49%" alt="Yarış ayarları">
</p>
<p align="center">
  <img src="ekran-goruntuleri/garaj.jpg" width="98%" alt="Garaj">
</p>

## Kurulum

1. [**Releases**](../../releases/latest) sayfasından `CornerCutters_Turkce_Yama_Kurulum.exe` dosyasını indir.
2. Oyunu kapat ve kurulumu çalıştır. Kurulum, oyunu Steam kütüphanelerinde kendisi bulur.
3. Oyunda **Ayarlar > Ekran > Dil > Türkçe**'yi seç. Steam'in dili Türkçe ise "Otomatik" de Türkçe açılır.

> Windows SmartScreen "bilgisayarınızı korudu" uyarısı verirse **Ek bilgi > Yine de çalıştır**'a tıkla (kurulum dosyası imzasız).

### Kaldırma

**Ayarlar > Uygulamalar** listesinden "Corner Cutters Türkçe Yama"yı kaldır. Kurulumda yedeklenen orijinal dosyalar geri yüklenir. Alternatif olarak Steam'de oyuna sağ tık > Özellikler > Yüklü Dosyalar > **Oyun dosyalarının bütünlüğünü doğrula** da oyunu orijinal hâline döndürür.

## Bilinmesi gerekenler

- **Türkçe, İtalyanca'nın yerine kurulur.** Oyunun dil listesi kodun içinde sabit olduğu için yeni dil eklemek yerine İtalyanca yuvası kullanılır; listede "Italiano" yerine "Türkçe" görünür.
- **Oyun güncellenirse** Steam yamalı dosyaları sıfırlayabilir. Metinler İngilizceye dönerse kurulumu yeniden çalıştırman yeterli. Güncellemede İngilizcesi değişen satırlar, çeviri güncellenene kadar İngilizce görünür.
- Oyun bazı yazıları kendisi büyük harfe çevirdiği için yer yer "İ" yerine "I" görülebilir.
- Pistteki tabela ve bina yazıları dokunun (resmin) parçası olduğu için İngilizce kalır.

## Nasıl çalışır?

Kurulum oyun dosyalarını içinde taşımaz; yamayı kullanıcının kendi dosyaları üzerinde yapar:

- `Corner Cutters_Data/resources.assets` içindeki `apex/loc/it/*` metin dosyaları `ceviri/` klasöründeki Türkçe JSON dosyalarıyla değiştirilir.
- `il2cpp_data/Metadata/global-metadata.dat` içindeki "Italiano" dil adı "Türkçe" ile (aynı bayt uzunluğu), Steam dil kodu "italian" ise "turkish" ile değiştirilir; böylece Steam dili Türkçe olanlarda otomatik seçim çalışır.
- `_source.json`, her metnin çevrildiği İngilizce sürümün SHA-1 özetini tutar; oyun İngilizcesi değişen satırları bu sayede tanıyıp İngilizce gösterir.
- Orijinal dosyalar `.bak` uzantısıyla yedeklenir.

## Depo yapısı

| Klasör | İçerik |
|---|---|
| `ceviri/` | Oyuna yazılan Türkçe metinler (oyunun kendi JSON biçiminde) |
| `kurulum/` | Yamalayıcı (C) ve NSIS kurulum sihirbazı betiği, simge ve görseller |
| `araclar/` | Çevirileri kuruluma gömen ve görselleri üreten Python betikleri |

### Kurulumu derlemek

Linux'ta (ya da WSL'de):

```sh
pip install ziglang      # Windows için C derleyicisi
sudo apt install nsis    # kurulum sihirbazı
./build.sh               # -> kurulum/CornerCutters_Turkce_Yama_Kurulum.exe
```

## Katkı

Çeviri hatası ya da daha iyi bir ifade önerin varsa [Issues](../../issues) üzerinden bildirebilir ya da `ceviri/` klasöründeki dosyayı düzenleyip pull request açabilirsin.

## Yasal not

Bu gayriresmî bir hayran çevirisidir; oyunun geliştiricisiyle bir bağlantısı yoktur. Corner Cutters ve oyunun içeriği sahiplerine aittir. Yamayı kullanmak için oyunun yasal bir kopyasına sahip olman gerekir.
