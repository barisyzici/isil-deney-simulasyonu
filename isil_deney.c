#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* --- Yardımcı Fonksiyon Prototipleri --- */
void tamponTemizle(void);
void satirOku(const char *mesaj, char *hedef, int boyut);
int okuInt(const char *mesaj);
double okuDouble(const char *mesaj);
double okuPozitif(const char *mesaj, int sifirYasak);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void cizgiYazdir(char karakter, int uzunluk);
int utf8Uzunluk(const char *metin);
void hizaliMetinYazdir(const char *metin, int genislik);
void tutanakUstBilgiYazdir(const char *muhendis, const char *sicilNo);
void tutanakEnBuyukEnKucukYazdir(const char **malzemeler, const double *sonuc, const char *birim);

/* --- Deney Fonksiyon Prototipleri --- */
int deney1(const char **malzemeler, const double *c, const double *m, const double *dT,
           const char *muhendis, const char *sicilNo);
int deney2(const char **malzemeler, const double *c, const double *Q, const double *m,
           const char *muhendis, const char *sicilNo);
int deney3(const char **malzemeler, const double *rho, const double *V,
           const char *muhendis, const char *sicilNo);
int deney4(const char **malzemeler, const double *rho, const double *c, const double *V,
           const char *muhendis, const char *sicilNo);
int deney5(const char **malzemeler, const double *alfa, const double *L0, const double *dT,
           const char *muhendis, const char *sicilNo);
int deney6(const char **malzemeler, const double *alfa, const double *V0, const double *dT,
           const char *muhendis, const char *sicilNo);
int deney7(const char **malzemeler, const double *k, const double *A, const double *d,
           const double *T1, const double *T2, const char *muhendis, const char *sicilNo);
int deney8(const char **malzemeler, const double *c, const double *m, const double *dT,
           const double *P, const char *muhendis, const char *sicilNo);
int deney9(const char **malzemeler, const double *c, const double *m1, const double *m2,
           const double *T1, const double *T2, const char *muhendis, const char *sicilNo);

/* --- Yardımcı Fonksiyon Tanımları --- */

/* scanf sonrasında veya hatalı girişte stdin tamponunu temizler */
void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Boşluk içerebilen metinleri (ad, sicil no vb.) güvenli şekilde okur */
void satirOku(const char *mesaj, char *hedef, int boyut) {
    printf("%s", mesaj);
    if (fgets(hedef, boyut, stdin) != NULL) {
        size_t nlIndis = strcspn(hedef, "\n");
        if (*(hedef + nlIndis) == '\n') {
            *(hedef + nlIndis) = '\0';
        } else {
            tamponTemizle();
        }
    }
}

/* Harf veya geçersiz karakter girildiğinde takılmadan tam sayı okur */
int okuInt(const char *mesaj) {
    int deger;
    int basarili;

    while (1) {
        printf("%s", mesaj);
        basarili = scanf("%d", &deger);
        tamponTemizle();
        if (basarili == 1) {
            return deger;
        }
        printf("Hata: Geçersiz tam sayı girdiniz. Lütfen tekrar deneyiniz.\n");
    }
}

/* Negatif olabilen (sıcaklık, ΔT, Q vb.) ondalıklı sayıları güvenli okur */
double okuDouble(const char *mesaj) {
    double deger;
    int basarili;

    while (1) {
        printf("%s", mesaj);
        basarili = scanf("%lf", &deger);
        tamponTemizle();
        if (basarili == 1) {
            return deger;
        }
        printf("Hata: Geçersiz sayısal değer girdiniz. Lütfen tekrar deneyiniz.\n");
    }
}

/* Negatif girilen değeri yalnızca ternary (?:) ile mutlak değere çevirir.
   sifirYasak != 0 ise sıfır girildiğinde uyarı verip tekrar ister. */
double okuPozitif(const char *mesaj, int sifirYasak) {
    double deger, mutlak;
    while (1) {
        deger = okuDouble(mesaj);
        mutlak = (deger < 0.0) ? -deger : deger;
        if (deger < 0.0) {
            printf("Bilgi: Negatif değer girildi, mutlak değeri (%g) kullanılıyor.\n", mutlak);
        }
        if (sifirYasak && mutlak == 0.0) {
            printf("Uyarı: Bu değer sıfıra bölme hatasına yol açacağı için 0 olamaz. Tekrar giriniz.\n");
            continue;
        }
        return mutlak;
    }
}

/* İşaretli karşılaştırma ile en büyük ve en küçük elemanın indisini bulur.
   Eşitlik durumunda küçük indis kazanır. */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* Tutanak ayıraç çizgisi yazdırır */
void cizgiYazdir(char karakter, int uzunluk) {
    int i;
    for (i = 0; i < uzunluk; i++) {
        putchar(karakter);
    }
    putchar('\n');
}

/* UTF-8 metindeki bayt değil gerçek karakter sayısını hesaplar */
int utf8Uzunluk(const char *metin) {
    int sayac = 0;
    const char *p = metin;

    while (*p != '\0') {
        if (((unsigned char)*p & 0xC0) != 0x80) {
            sayac++;
        }
        p++;
    }
    return sayac;
}

/* UTF-8 karakter uzunluğuna göre sağa boşluk ekleyerek metni hizalar */
void hizaliMetinYazdir(const char *metin, int genislik) {
    int i;
    int uzunluk = utf8Uzunluk(metin);

    printf("%s", metin);
    for (i = uzunluk; i < genislik; i++) {
        putchar(' ');
    }
}

/* Tutanağın üst başlık (44 karakter genişlik, ortalı) ve mühendis bilgilerini yazdırır */
void tutanakUstBilgiYazdir(const char *muhendis, const char *sicilNo) {
    printf("\n============== DENEY TUTANAĞI ==============\n");
    printf("Mühendis : %s\n", muhendis);
    printf("Sicil No : %s\n", sicilNo);
}

/* En yüksek ve en düşük malzeme satırlarını yazdırır */
void tutanakEnBuyukEnKucukYazdir(const char **malzemeler, const double *sonuc, const char *birim) {
    int maxIndis = 0;
    int minIndis = 0;

    enBuyukEnKucuk(sonuc, MALZEME_SAYISI, &maxIndis, &minIndis);
    cizgiYazdir('-', 44);
    printf("En yüksek : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuc + maxIndis), birim);
    printf("En düşük  : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuc + minIndis), birim);
    cizgiYazdir('=', 44);
}

/* --- Deney Fonksiyonları --- */

/* Deney 1: Isı Miktarı (Q = m * c * ΔT) */
int deney1(const char **malzemeler, const double *c, const double *m, const double *dT,
           const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 1 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT);
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 1  : Isı Miktarı (m = %g kg, ΔT = %g °C)\n", *m, *dT);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": Q = %.2f J\n", *(sonuc + i));
    }

    if (*dT < 0.0) {
        printf("Yorum     : Cisim ısı verdi\n");
    } else if (*dT > 0.0) {
        printf("Yorum     : Cisim ısı aldı\n");
    } else {
        printf("Yorum     : Isı alışverişi yok\n");
    }

    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "J");
    free(sonuc);
    return 1;
}

/* Deney 2: Sıcaklık Değişimi (ΔT = Q / (m * c)) */
int deney2(const char **malzemeler, const double *c, const double *Q, const double *m,
           const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 2 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*Q) / ((*m) * (*(c + i)));
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 2  : Sıcaklık Değişimi (Q = %g J, m = %g kg)\n", *Q, *m);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": ΔT = %.2f °C\n", *(sonuc + i));
    }

    if (*Q > 0.0) {
        printf("Yorum     : Isı alındığı için sıcaklık arttı\n");
    } else if (*Q < 0.0) {
        printf("Yorum     : Isı verildiği için sıcaklık azaldı\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadığı için sıcaklık değişmedi\n");
    }

    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "°C");
    free(sonuc);
    return 1;
}

/* Deney 3: Kütle Ölçümü (m = rho * V) */
int deney3(const char **malzemeler, const double *rho, const double *V,
           const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 3 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*(rho + i)) * (*V);
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 3  : Kütle Ölçümü (V = %g m³)\n", *V);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": m = %.2f kg\n", *(sonuc + i));
    }

    printf("Yorum     : Aynı hacimde özkütlesi büyük malzemenin kütlesi daha fazladır\n");
    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "kg");
    free(sonuc);
    return 1;
}

/* Deney 4: Isı Sığası (kütle = rho * V, C = kütle * c) */
int deney4(const char **malzemeler, const double *rho, const double *c, const double *V,
           const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 4 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * (*V);
        *(sonuc + i) = kutle * (*(c + i));
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 4  : Isı Sığası (V = %g m³)\n", *V);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": C = %.2f J/K\n", *(sonuc + i));
    }

    printf("Yorum     : Isı sığası yüksek malzemenin sıcaklığını 1 K değiştirmek daha zordur\n");
    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "J/K");
    free(sonuc);
    return 1;
}

/* Deney 5: Boyca Uzama (ΔL = L0 * alfa * ΔT) */
int deney5(const char **malzemeler, const double *alfa, const double *L0, const double *dT,
           const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 5 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double dL_metre = (*L0) * (*(alfa + i)) * (*dT);
        *(sonuc + i) = dL_metre * 1000.0; /* mm cinsinden saklanır */
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 5  : Boyca Uzama (L0 = %g m, ΔT = %g °C)\n", *L0, *dT);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double dL_mm = *(sonuc + i);
        double abs_dL = (dL_mm < 0.0) ? -dL_mm : dL_mm;
        double gosterilen = (abs_dL < 0.01) ? (dL_mm * 1000.0) : dL_mm;
        const char *birim = (abs_dL < 0.01) ? "µm" : "mm";
        double L = (*L0) + (dL_mm / 1000.0);

        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": ΔL = %.2f %s, L = %.6f m\n", gosterilen, birim, L);
    }

    if (*dT > 0.0) {
        printf("Yorum     : Sıcaklık arttığı için malzemelerde boyca uzama gerçekleşti\n");
    } else if (*dT < 0.0) {
        printf("Yorum     : Sıcaklık azaldığı için malzemelerde boyca kısalma gerçekleşti\n");
    } else {
        printf("Yorum     : Sıcaklık sabit kaldığı için boy değişmedi\n");
    }

    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "mm");
    free(sonuc);
    return 1;
}

/* Deney 6: Hacimce Genleşme (ΔV = V0 * 3 * alfa * ΔT, cm³) */
int deney6(const char **malzemeler, const double *alfa, const double *V0, const double *dT,
           const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 6 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*V0) * (3.0 * (*(alfa + i))) * (*dT) * 1e6; /* 1 m³ = 1e6 cm³ */
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 6  : Hacimce Genleşme (V0 = %g m³, ΔT = %g °C)\n", *V0, *dT);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": ΔV = %.2f cm³\n", *(sonuc + i));
    }

    if (*dT > 0.0) {
        printf("Yorum     : Sıcaklık artışı malzemelerde hacim artışına neden oldu\n");
    } else if (*dT < 0.0) {
        printf("Yorum     : Sıcaklık düşüşü malzemelerde hacim büzülmesine neden oldu\n");
    } else {
        printf("Yorum     : Sıcaklık değişimi olmadığı için hacim sabit kaldı\n");
    }

    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "cm³");
    free(sonuc);
    return 1;
}

/* Deney 7: Isı İletimi (P = k * A * (T1 - T2) / d) */
int deney7(const char **malzemeler, const double *k, const double *A, const double *d,
           const double *T1, const double *T2, const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 7 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 7  : Isı İletimi (A = %g m², d = %g m, T1 = %g °C, T2 = %g °C)\n",
           *A, *d, *T1, *T2);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": P = %.2f W\n", *(sonuc + i));
    }

    if (*T1 > *T2) {
        printf("Yorum     : Isı sıcak taraftan soğuğa akıyor\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : Isı akış yönü ters (T2 tarafı daha sıcak)\n");
    } else {
        printf("Yorum     : Isı akışı yok\n");
    }

    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "W");
    free(sonuc);
    return 1;
}

/* Deney 8: Isıtıcı Süresi (t = m * c * ΔT / P) */
int deney8(const char **malzemeler, const double *c, const double *m, const double *dT,
           const double *P, const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 8 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT) / (*P);
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 8  : Isıtıcı Süresi (m = %g kg, ΔT = %g °C, P = %g W)\n", *m, *dT, *P);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        long toplamSn = (long)(*(sonuc + i));
        long dk = toplamSn / 60;
        long sn = toplamSn % 60;

        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": t = %.2f s (%02ld dk : %02ld sn)\n", *(sonuc + i), dk, sn);
    }

    printf("Yorum     : Özgül ısısı yüksek olan malzemenin ısınma süresi daha uzundur\n");
    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "s");
    free(sonuc);
    return 1;
}

/* Deney 9: Isıl Denge (Tson = (m1*c*T1 + m2*C_SU*T2) / (m1*c + m2*C_SU)) */
int deney9(const char **malzemeler, const double *c, const double *m1, const double *m2,
           const double *T1, const double *T2, const char *muhendis, const char *sicilNo) {
    int i;
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Uyarı: Bellek ayrılamadı! Deney 9 gerçekleştirilemedi.\n");
        return 0;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (*m1) * (*(c + i)) * (*T1) + (*m2) * C_SU * (*T2);
        double payda = (*m1) * (*(c + i)) + (*m2) * C_SU;
        *(sonuc + i) = pay / payda;
    }

    tutanakUstBilgiYazdir(muhendis, sicilNo);
    printf("Deney 9  : Isıl Denge (m1 = %g kg, T1 = %g °C, m2 = %g kg, T2 = %g °C)\n",
           *m1, *T1, *m2, *T2);
    cizgiYazdir('-', 44);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliMetinYazdir(*(malzemeler + i), 10);
        printf(": Tson = %.2f °C\n", *(sonuc + i));
    }

    if (*T1 > *T2) {
        printf("Yorum     : Malzeme ısı verdi, su ısı aldı\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : Malzeme ısı aldı, su ısı verdi\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadı\n");
    }

    tutanakEnBuyukEnKucukYazdir(malzemeler, sonuc, "°C");
    free(sonuc);
    return 1;
}

/* --- Ana Program --- */
int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    /* Paralel malzeme dizileri */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    double c_ozgul[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    double rho[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    double alfa[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    double k_iletken[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAdi[100];
    char sicilNo[50];
    int secim;
    int deneySayisi = 0;

    cizgiYazdir('=', 70);
    printf("              ISIL DENEY SİMÜLASYONU - OTURUM AÇILIŞI\n");
    cizgiYazdir('=', 70);
    satirOku("Mühendis Adı Soyadı : ", muhendisAdi, (int)sizeof(muhendisAdi));
    satirOku("Sicil Numarası      : ", sicilNo, (int)sizeof(sicilNo));

    do {
        putchar('\n');
        cizgiYazdir('-', 70);
        printf("DENEY MENÜSÜ (Oturumda Yapılan Deney: %d)\n", deneySayisi);
        cizgiYazdir('-', 70);
        printf("1 - Deney 1: Isı Miktarı (Q = m · c · ΔT)\n");
        printf("2 - Deney 2: Sıcaklık Değişimi (ΔT = Q / (m · c))\n");
        printf("3 - Deney 3: Kütle Ölçümü (m = ρ · V)\n");
        printf("4 - Deney 4: Isı Sığası (C = ρ·V·c)\n");
        printf("5 - Deney 5: Boyca Uzama (ΔL = L0 · α · ΔT)\n");
        printf("6 - Deney 6: Hacimce Genleşme (ΔV = V0 · 3α · ΔT)\n");
        printf("7 - Deney 7: Isı İletimi (P = k · A · (T1 - T2) / d)\n");
        printf("8 - Deney 8: Isıtıcı Süresi (t = m · c · ΔT / P)\n");
        printf("9 - Deney 9: Isıl Denge (Tson)\n");
        printf("0 - Çıkış\n");
        cizgiYazdir('-', 70);

        secim = okuInt("Seçiminiz: ");

        switch (secim) {
            case 1: {
                double m = okuPozitif("Kütle m (kg): ", 0);
                double dT = okuDouble("Sıcaklık farkı ΔT (°C): ");
                if (deney1(malzemeler, c_ozgul, &m, &dT, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 2: {
                double Q = okuDouble("Isı miktarı Q (J): ");
                double m = okuPozitif("Kütle m (kg): ", 1);
                if (deney2(malzemeler, c_ozgul, &Q, &m, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 3: {
                double V = okuPozitif("Hacim V (m³): ", 0);
                if (deney3(malzemeler, rho, &V, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 4: {
                double V = okuPozitif("Hacim V (m³): ", 0);
                if (deney4(malzemeler, rho, c_ozgul, &V, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 5: {
                double L0 = okuPozitif("İlk boy L0 (m): ", 0);
                double dT = okuDouble("Sıcaklık farkı ΔT (°C): ");
                if (deney5(malzemeler, alfa, &L0, &dT, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 6: {
                double V0 = okuPozitif("İlk hacim V0 (m³): ", 0);
                double dT = okuDouble("Sıcaklık farkı ΔT (°C): ");
                if (deney6(malzemeler, alfa, &V0, &dT, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 7: {
                double A = okuPozitif("Kesit alanı A (m²): ", 0);
                double d = okuPozitif("Kalınlık d (m): ", 1);
                double T1 = okuDouble("1. yüzey sıcaklığı T1 (°C): ");
                double T2 = okuDouble("2. yüzey sıcaklığı T2 (°C): ");
                if (deney7(malzemeler, k_iletken, &A, &d, &T1, &T2, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 8: {
                double m = okuPozitif("Kütle m (kg): ", 0);
                double dT;
                double P;
                while (1) {
                    dT = okuDouble("Sıcaklık farkı ΔT (°C): ");
                    if (dT < 0.0) {
                        printf("Uyarı: Isıtıcı süresi deneyinde ΔT negatif olamaz. Tekrar giriniz.\n");
                        continue;
                    }
                    break;
                }
                P = okuPozitif("Isıtıcı gücü P (W): ", 1);
                if (deney8(malzemeler, c_ozgul, &m, &dT, &P, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 9: {
                double m1, m2;
                double T1, T2;
                while (1) {
                    m1 = okuPozitif("Malzeme kütlesi m1 (kg): ", 0);
                    m2 = okuPozitif("Su kütlesi m2 (kg): ", 0);
                    if (m1 == 0.0 && m2 == 0.0) {
                        printf("Uyarı: m1 ve m2 aynı anda 0 olamaz. İkisini de yeniden giriniz.\n");
                        continue;
                    }
                    break;
                }
                T1 = okuDouble("Malzeme ilk sıcaklığı T1 (°C): ");
                T2 = okuDouble("Su ilk sıcaklığı T2 (°C): ");
                if (deney9(malzemeler, c_ozgul, &m1, &m2, &T1, &T2, muhendisAdi, sicilNo)) {
                    deneySayisi++;
                }
                break;
            }
            case 0:
                putchar('\n');
                cizgiYazdir('=', 70);
                printf("Oturum sonlandırıldı.\n");
                printf("Mühendis: %s (Sicil: %s)\n", muhendisAdi, sicilNo);
                printf("Bu oturumda yapılan toplam deney sayısı: %d\n", deneySayisi);
                cizgiYazdir('=', 70);
                break;
            default:
                printf("Uyarı: Geçersiz menü seçimi! Lütfen 0-9 arasında bir değer giriniz.\n");
                break;
        }
    } while (secim != 0);

    return 0;
}
