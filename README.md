# Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği, Algoritmalar ve Programlama dersi proje ödevi (2026-2027 Güz).

Bir malzeme mühendisinin laboratuvarda **sekiz farklı malzeme** (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) üzerinde yaptığı **dokuz ısıl deneyi** taklit eden, yalnızca **C diliyle** yazılmış konsol tabanlı bir simülasyondur. Grafik arayüz kullanmaz; sonuçlar bir "deney tutanağı" olarak metin halinde yazdırılır.

- Hazırlayan: Barış Yazıcı Öğrenci No: 22360859049, Şube: 1
- Ders: Algoritmalar ve Programlama

## Özellikler

- Açılışta mühendis adı ve sicil numarası alınır, tüm tutanaklarda yer alır.
- Her deney sekiz malzeme için ayrı ayrı hesaplanır, sonuçlar alt alta yazılır.
- Her deneyin sonunda **en yüksek** ve **en düşük** sonucu veren malzeme belirtilir.
- Her deneyden sonra menüye dönülür; `0` ile çıkışta oturumda yapılan deney sayısı yazdırılır.
- Hatalı girişlerde (harf, menü dışı seçim, sıfıra bölme, negatif ΔT) program çökmez, uyarı verip değeri yeniden ister.
- Türkçe karakterler Windows konsolunda UTF-8 ile doğru görüntülenir.

## Deneyler

| No | Deney | Formül | Çıktı |
|----|-------|--------|-------|
| 1 | Isı Miktarı | Q = m·c·ΔT | J |
| 2 | Sıcaklık Değişimi | ΔT = Q / (m·c) | °C |
| 3 | Kütle Ölçümü | m = ρ·V | kg |
| 4 | Isı Sığası | C = ρ·V·c | J/K |
| 5 | Boyca Uzama | ΔL = L₀·α·ΔT, L = L₀ + ΔL | mm, m |
| 6 | Hacimce Genleşme | ΔV = V₀·3α·ΔT | cm³ |
| 7 | Isı İletimi | P = k·A·(T₁ − T₂) / d | W |
| 8 | Isıtıcı Süresi | t = m·c·ΔT / P | s, dk:sn |
| 9 | Isıl Denge | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) | °C |

Birimler SI'dır. Sıcaklıklar °C girilir, ΔT için 1 °C = 1 K kabul edilir.

## Derleme ve çalıştırma

GCC (veya Clang) gerekir. Kaynak dosya **UTF-8** kaydedilmelidir.

```bash
gcc -std=c99 -Wall -Wextra isil_deney.c -o isil_deney
```

Windows (PowerShell):

```powershell
chcp 65001
.\isil_deney.exe
```

Linux / macOS:

```bash
./isil_deney
```

## Örnek çıktı

Deney 1, m = 1 kg, ΔT = 10 °C:

```
============== DENEY TUTANAĞI ==============
Mühendis : Ad Soyad
Sicil No : 12345
Deney 1  : Isı Miktarı (m = 1 kg, ΔT = 10 °C)
--------------------------------------------
Alüminyum : Q = 9000.00 J
Bakır     : Q = 3850.00 J
Demir     : Q = 4500.00 J
Gümüş     : Q = 2350.00 J
Altın     : Q = 1290.00 J
Kurşun    : Q = 1280.00 J
Titanyum  : Q = 5230.00 J
Cam       : Q = 8400.00 J
Yorum     : Cisim ısı aldı
--------------------------------------------
En yüksek : Alüminyum (9000.00 J)
En düşük  : Kurşun (1280.00 J)
============================================
```

## Kod yapısı

Proje tek dosyadan oluşur: `isil_deney.c`.

- **Veriler:** `struct` kullanılmaz; malzeme adları `const char *malzemeler[8]`, özgül ısı, özkütle, boyca uzama katsayısı ve ısı iletkenliği dört ayrı `double` dizisinde, aynı indisle tutulur (0 = Alüminyum, 7 = Cam). Suyun özgül ısısı `C_SU` sabitidir.
- **Deney fonksiyonları:** `deney1` ... `deney9`. Malzeme dizileri ve girdiler pointer olarak gönderilir.
- **Pointer aritmetiği:** dizi elemanlarına yalnızca `*(p + i)` ile erişilir.
- **Dinamik bellek:** her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrol edilir, yazdırma sonrası `free` ile serbest bırakılır.
- **Ortak fonksiyon:** `enBuyukEnKucuk` en yüksek ve en düşük malzemeyi bulur (işaretli karşılaştırma, eşitlikte küçük indis).
- **Girdi doğrulama:** negatif olamayan büyüklükler (kütle, uzunluk, alan, hacim, kalınlık, güç) ternary operatörüyle mutlak değere çevrilir; sıfıra bölme oluşturan girişlerde değer yeniden istenir.

## Yapay zekâ desteği

Kod geliştirme sürecinde Google Antigravity ortamındaki Gemini ve Anthropic'in Claude yapay zekâ araçlarından yararlanılmıştır. Ayrıntılar proje raporunda belirtilmiştir.
