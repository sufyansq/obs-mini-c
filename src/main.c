/* 230710077 - Sufian Samih Abedalqader ALQATAWNA */
/* Ders: Algoritma ve Programlamaya Giris - Donem Projesi: OBS Mini */

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DOSYA_ADI "ogrenci_kayitlari.txt"
#define ALAN_UZUNLUK 50
#define BASLANGIC_KAPASITE 16

/* Ogrenci kayit yapisi (struct) */
typedef struct {
    int  numara;
    char ad[ALAN_UZUNLUK];
    char soyad[ALAN_UZUNLUK];
    char bolum[ALAN_UZUNLUK];
} Ogrenci;

/* Dinamik bellek ile yonetilen ogrenci listesi */
typedef struct {
    Ogrenci *veri;
    size_t   boyut;
    size_t   kapasite;
} OgrenciListesi;

/* Bellek ve liste yardimcilari */
static int  liste_baslat(OgrenciListesi *liste);
static void liste_temizle(OgrenciListesi *liste);
static int  liste_kapasite_artir(OgrenciListesi *liste);
static int  ogrenci_no_ara(const OgrenciListesi *liste, int numara);
static int  numara_karsilastir(const void *a, const void *b);
static int  metin_esit_duyarsiz(const char *a, const char *b);

/* Guvenli girdi yardimcilari */
static void bosluk_kirp(char *metin);
static int  guvenli_int_oku(const char *istem, int *sonuc);
static int  guvenli_metin_oku(const char *istem, char *hedef, size_t boyut);
static void devam_bekle(void);

/* Dosya islemleri */
static void dosya_oku(OgrenciListesi *liste, const char *dosya_adi);
static int  dosya_kaydet(const OgrenciListesi *liste, const char *dosya_adi);

/* Menu ve fonksiyonel gereksinimler */
static void menu_goster(void);
static void ogrenci_listele(const OgrenciListesi *liste);
static void ogrenci_ekle(OgrenciListesi *liste);
static void ogrenci_sil(OgrenciListesi *liste);
static void ogrenci_guncelle(OgrenciListesi *liste);
static void ogrenci_ara(const OgrenciListesi *liste);
static void bolum_raporu(const OgrenciListesi *liste);
static void raporlama(const OgrenciListesi *liste);

int main(void) {
    OgrenciListesi liste;
    if (!liste_baslat(&liste)) {
        fprintf(stderr, "Hata: Bellek ayrilamadi!\n");
        return 1;
    }

    dosya_oku(&liste, DOSYA_ADI);

    int secim = 0;
    do {
        menu_goster();
        if (!guvenli_int_oku("Secim: ", &secim)) {
            printf("\nGiris sonlandi. Veriler kaydediliyor...\n");
            dosya_kaydet(&liste, DOSYA_ADI);
            break;
        }

        switch (secim) {
            case 1: ogrenci_listele(&liste); break;
            case 2: ogrenci_ekle(&liste); break;
            case 3: ogrenci_sil(&liste); break;
            case 4: ogrenci_guncelle(&liste); break;
            case 5: ogrenci_ara(&liste); break;
            case 6: raporlama(&liste); break;
            case 7:
                if (dosya_kaydet(&liste, DOSYA_ADI)) {
                    printf("Veriler '%s' dosyasina kaydedildi.\n", DOSYA_ADI);
                }
                break;
            case 8:
                printf("\nVeriler kaydediliyor ve cikis yapiliyor...\n");
                dosya_kaydet(&liste, DOSYA_ADI);
                break;
            default:
                printf("Hatali secim! Lutfen 1-8 arasinda bir sayi girin.\n");
                break;
        }

        if (secim != 8) {
            devam_bekle();
        }
    } while (secim != 8);

    liste_temizle(&liste);
    return 0;
}

/* ========================================================================= */
/* Bellek ve Liste Yonetimi                                                  */
/* ========================================================================= */

static int liste_baslat(OgrenciListesi *liste) {
    liste->veri = (Ogrenci *)malloc(BASLANGIC_KAPASITE * sizeof(Ogrenci));
    if (liste->veri == NULL) {
        liste->boyut = 0;
        liste->kapasite = 0;
        return 0;
    }
    liste->boyut = 0;
    liste->kapasite = BASLANGIC_KAPASITE;
    return 1;
}

static void liste_temizle(OgrenciListesi *liste) {
    free(liste->veri);
    liste->veri = NULL;
    liste->boyut = 0;
    liste->kapasite = 0;
}

static int liste_kapasite_artir(OgrenciListesi *liste) {
    size_t yeni_kap = (liste->kapasite == 0) ? BASLANGIC_KAPASITE : liste->kapasite * 2;
    Ogrenci *yeni_veri = (Ogrenci *)realloc(liste->veri, yeni_kap * sizeof(Ogrenci));
    if (yeni_veri == NULL) {
        return 0;
    }
    liste->veri = yeni_veri;
    liste->kapasite = yeni_kap;
    return 1;
}

static int ogrenci_no_ara(const OgrenciListesi *liste, int numara) {
    for (size_t i = 0; i < liste->boyut; i++) {
        if (liste->veri[i].numara == numara) {
            return (int)i;
        }
    }
    return -1;
}

static int numara_karsilastir(const void *a, const void *b) {
    const Ogrenci *oa = (const Ogrenci *)a;
    const Ogrenci *ob = (const Ogrenci *)b;
    if (oa->numara < ob->numara) return -1;
    if (oa->numara > ob->numara) return 1;
    return 0;
}

static int metin_esit_duyarsiz(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

/* ========================================================================= */
/* Guvenli Girdi Yardimcilari                                                */
/* ========================================================================= */

static void bosluk_kirp(char *metin) {
    size_t uzunluk = strlen(metin);
    while (uzunluk > 0 && isspace((unsigned char)metin[uzunluk - 1])) {
        metin[--uzunluk] = '\0';
    }
    size_t bas = 0;
    while (metin[bas] != '\0' && isspace((unsigned char)metin[bas])) {
        bas++;
    }
    if (bas > 0) {
        memmove(metin, metin + bas, uzunluk - bas + 1);
    }
}

static int guvenli_int_oku(const char *istem, int *sonuc) {
    char satir[128];
    while (1) {
        printf("%s", istem);
        if (fgets(satir, sizeof(satir), stdin) == NULL) {
            return 0;
        }
        bosluk_kirp(satir);
        if (satir[0] == '\0') {
            printf("Bos giris yapilamaz. Lutfen gecerli bir tamsayi girin.\n");
            continue;
        }
        char *son = NULL;
        errno = 0;
        long deger = strtol(satir, &son, 10);
        if (errno != 0 || son == satir || *son != '\0' || deger < INT_MIN || deger > INT_MAX) {
            printf("Gecersiz sayi! Lutfen sadece rakam girin.\n");
            continue;
        }
        *sonuc = (int)deger;
        return 1;
    }
}

static int guvenli_metin_oku(const char *istem, char *hedef, size_t boyut) {
    char satir[256];
    while (1) {
        printf("%s", istem);
        if (fgets(satir, sizeof(satir), stdin) == NULL) {
            return 0;
        }
        bosluk_kirp(satir);
        if (satir[0] == '\0') {
            printf("Bu alan bos birakilamaz. Lutfen tekrar girin.\n");
            continue;
        }
        if (strchr(satir, ',') != NULL) {
            printf("Hata: Kayit ayirici olan virgul (,) kullanilamaz.\n");
            continue;
        }
        strncpy(hedef, satir, boyut - 1);
        hedef[boyut - 1] = '\0';
        return 1;
    }
}

static void devam_bekle(void) {
    char gecici[16];
    printf("\nDevam etmek icin ENTER'a basin...");
    if (fgets(gecici, sizeof(gecici), stdin) == NULL) {
        return;
    }
}

/* ========================================================================= */
/* Dosya Islemleri                                                           */
/* ========================================================================= */

/* Hem 'numara, ad, soyad, bolum' hem de 'numara ad soyad bolum' formatini okur */
static void dosya_oku(OgrenciListesi *liste, const char *dosya_adi) {
    FILE *dosya = fopen(dosya_adi, "r");
    if (dosya == NULL) {
        printf("'%s' bulunamadi. Kayit yapildiginda yeni dosya olusturulacak.\n", dosya_adi);
        return;
    }

    char satir[256];
    while (fgets(satir, sizeof(satir), dosya) != NULL) {
        bosluk_kirp(satir);
        if (satir[0] == '\0') continue;

        Ogrenci ogr;
        memset(&ogr, 0, sizeof(ogr));
        int okundu = 0;

        if (strchr(satir, ',') != NULL) {
            if (sscanf(satir, " %d , %49[^,] , %49[^,] , %49[^\n]",
                       &ogr.numara, ogr.ad, ogr.soyad, ogr.bolum) == 4) {
                bosluk_kirp(ogr.ad);
                bosluk_kirp(ogr.soyad);
                bosluk_kirp(ogr.bolum);
                okundu = 1;
            }
        } else {
            if (sscanf(satir, "%d %49s %49s %49s",
                       &ogr.numara, ogr.ad, ogr.soyad, ogr.bolum) == 4) {
                okundu = 1;
            }
        }

        if (!okundu || ogr.numara <= 0) continue;
        if (ogrenci_no_ara(liste, ogr.numara) != -1) continue;

        if (liste->boyut == liste->kapasite && !liste_kapasite_artir(liste)) {
            fprintf(stderr, "Uyari: Bellek yetersiz, kalan satirlar yuklenemedi.\n");
            break;
        }
        liste->veri[liste->boyut++] = ogr;
    }

    fclose(dosya);
    printf("'%s' dosyasindan %zu ogrenci yuklendi.\n", dosya_adi, liste->boyut);
}

static int dosya_kaydet(const OgrenciListesi *liste, const char *dosya_adi) {
    FILE *dosya = fopen(dosya_adi, "w");
    if (dosya == NULL) {
        fprintf(stderr, "Hata: '%s' dosyasi yazmak icin acilamadi!\n", dosya_adi);
        return 0;
    }

    for (size_t i = 0; i < liste->boyut; i++) {
        fprintf(dosya, "%d, %s, %s, %s\n",
                liste->veri[i].numara,
                liste->veri[i].ad,
                liste->veri[i].soyad,
                liste->veri[i].bolum);
    }

    fclose(dosya);
    return 1;
}

/* ========================================================================= */
/* Menu ve Uygulama Fonksiyonlari                                            */
/* ========================================================================= */

static void menu_goster(void) {
    printf("\n===== OBS MINI =====\n\n");
    printf("1) Ogrenci Listele\n");
    printf("2) Ogrenci Ekle\n");
    printf("3) Ogrenci Sil\n");
    printf("4) Ogrenci Guncelle\n");
    printf("5) Ogrenci Ara\n");
    printf("6) Raporlama\n");
    printf("7) Kaydet\n");
    printf("8) Cikis\n\n");
}

/* Tum ogrencileri numara sirasina gore artan sekilde listeler */
static void ogrenci_listele(const OgrenciListesi *liste) {
    printf("\n--- Ogrenci Listesi ---\n");
    if (liste->boyut == 0) {
        printf("Listede ogrenci yok.\n");
        return;
    }

    /* Orijinal diziyi bozmadan siralama icin dinamik kopya olustur */
    Ogrenci *sirali = (Ogrenci *)malloc(liste->boyut * sizeof(Ogrenci));
    if (sirali == NULL) {
        fprintf(stderr, "Bellek hatasi!\n");
        return;
    }
    memcpy(sirali, liste->veri, liste->boyut * sizeof(Ogrenci));
    qsort(sirali, liste->boyut, sizeof(Ogrenci), numara_karsilastir);

    printf("%-6s %-10s %-18s %-18s %-20s\n", "Sira", "Numara", "Ad", "Soyad", "Bolum");
    printf("-----  ---------  -----------------  -----------------  --------------------\n");
    for (size_t i = 0; i < liste->boyut; i++) {
        printf("%-6zu %-10d %-18s %-18s %-20s\n",
               i + 1,
               sirali[i].numara,
               sirali[i].ad,
               sirali[i].soyad,
               sirali[i].bolum);
    }
    printf("\nToplam %zu ogrenci listelendi.\n", liste->boyut);

    free(sirali);
}

static void ogrenci_ekle(OgrenciListesi *liste) {
    printf("\n--- Ogrenci Ekle ---\n");

    int yeni_numara = 0;
    if (!guvenli_int_oku("Numara: ", &yeni_numara)) return;
    if (yeni_numara <= 0) {
        printf("Hata: Ogrenci numarasi pozitif bir tamsayi olmalidir!\n");
        return;
    }

    int k = ogrenci_no_ara(liste, yeni_numara);
    if (k != -1) {
        printf("Bu numara zaten kayitli!\n");
        printf("Mevcut ogrenci: %d - %s %s (%s)\n",
               liste->veri[k].numara,
               liste->veri[k].ad,
               liste->veri[k].soyad,
               liste->veri[k].bolum);
        return;
    }

    Ogrenci yeni;
    memset(&yeni, 0, sizeof(yeni));
    yeni.numara = yeni_numara;

    if (!guvenli_metin_oku("Ad: ", yeni.ad, sizeof(yeni.ad))) return;
    if (!guvenli_metin_oku("Soyad: ", yeni.soyad, sizeof(yeni.soyad))) return;
    if (!guvenli_metin_oku("Bolum: ", yeni.bolum, sizeof(yeni.bolum))) return;

    if (liste->boyut == liste->kapasite && !liste_kapasite_artir(liste)) {
        fprintf(stderr, "Hata: Bellek ayrilamadigi icin ogrenci eklenemedi!\n");
        return;
    }

    liste->veri[liste->boyut++] = yeni;
    printf("Ogrenci eklendi.\n");
}

static void ogrenci_sil(OgrenciListesi *liste) {
    printf("\n--- Ogrenci Sil ---\n");
    if (liste->boyut == 0) {
        printf("Listede ogrenci yok.\n");
        return;
    }

    int numara = 0;
    if (!guvenli_int_oku("Silinecek ogrencinin numarasi: ", &numara)) return;

    int k = ogrenci_no_ara(liste, numara);
    if (k == -1) {
        printf("%d numarali ogrenci bulunamadi!\n", numara);
        return;
    }

    printf("Silinecek ogrenci: %d - %s %s (%s)\n",
           liste->veri[k].numara,
           liste->veri[k].ad,
           liste->veri[k].soyad,
           liste->veri[k].bolum);

    char onay[16];
    printf("Emin misiniz? (E/H): ");
    if (fgets(onay, sizeof(onay), stdin) == NULL) return;
    bosluk_kirp(onay);

    if (onay[0] != 'E' && onay[0] != 'e') {
        printf("Silme islemi iptal edildi.\n");
        return;
    }

    for (size_t j = (size_t)k; j + 1 < liste->boyut; j++) {
        liste->veri[j] = liste->veri[j + 1];
    }
    liste->boyut--;
    printf("Ogrenci silindi.\n");
}

static void ogrenci_guncelle(OgrenciListesi *liste) {
    printf("\n--- Ogrenci Guncelle ---\n");
    if (liste->boyut == 0) {
        printf("Listede ogrenci yok.\n");
        return;
    }

    int numara = 0;
    if (!guvenli_int_oku("Guncellenecek ogrencinin numarasi: ", &numara)) return;

    int k = ogrenci_no_ara(liste, numara);
    if (k == -1) {
        printf("%d numarali ogrenci bulunamadi!\n", numara);
        return;
    }

    Ogrenci *hedef = &liste->veri[k];
    printf("Mevcut bilgiler: %d - %s %s (%s)\n\n",
           hedef->numara, hedef->ad, hedef->soyad, hedef->bolum);

    if (!guvenli_metin_oku("Yeni Ad: ", hedef->ad, sizeof(hedef->ad))) return;
    if (!guvenli_metin_oku("Yeni Soyad: ", hedef->soyad, sizeof(hedef->soyad))) return;
    if (!guvenli_metin_oku("Yeni Bolum: ", hedef->bolum, sizeof(hedef->bolum))) return;

    printf("Ogrenci bilgileri guncellendi.\n");
}

static void ogrenci_ara(const OgrenciListesi *liste) {
    printf("\n--- Ogrenci Ara ---\n");
    if (liste->boyut == 0) {
        printf("Listede ogrenci yok.\n");
        return;
    }

    printf("1) Numaraya gore ara\n");
    printf("2) Ada gore ara\n");
    int secim = 0;
    if (!guvenli_int_oku("Secim (1 veya 2): ", &secim)) return;

    if (secim == 1) {
        int numara = 0;
        if (!guvenli_int_oku("Ogrenci numarasi: ", &numara)) return;

        int k = ogrenci_no_ara(liste, numara);
        if (k == -1) {
            printf("%d numarali ogrenci bulunamadi!\n", numara);
        } else {
            printf("Bulundu: %d - %s %s (%s)\n",
                   liste->veri[k].numara,
                   liste->veri[k].ad,
                   liste->veri[k].soyad,
                   liste->veri[k].bolum);
        }
    } else if (secim == 2) {
        char aranan_ad[ALAN_UZUNLUK];
        if (!guvenli_metin_oku("Ogrenci adi: ", aranan_ad, sizeof(aranan_ad))) return;

        int bulunan = 0;
        for (size_t i = 0; i < liste->boyut; i++) {
            if (metin_esit_duyarsiz(liste->veri[i].ad, aranan_ad)) {
                printf("Bulundu: %d - %s %s (%s)\n",
                       liste->veri[i].numara,
                       liste->veri[i].ad,
                       liste->veri[i].soyad,
                       liste->veri[i].bolum);
                bulunan++;
            }
        }
        if (bulunan == 0) {
            printf("'%s' adinda ogrenci bulunamadi!\n", aranan_ad);
        }
    } else {
        printf("Hatali secim! Lutfen 1 veya 2 girin.\n");
    }
}

/* Pointer ve dinamik bellek (malloc/free) ile bolum bazli istatistik hesaplar */
static void bolum_raporu(const OgrenciListesi *liste) {
    char **bolumler = (char **)malloc(liste->boyut * sizeof(char *));
    int   *sayilar  = (int *)malloc(liste->boyut * sizeof(int));

    if (bolumler == NULL || sayilar == NULL) {
        free(bolumler);
        free(sayilar);
        fprintf(stderr, "Bellek hatasi!\n");
        return;
    }

    size_t farkli_sayi = 0;
    for (size_t i = 0; i < liste->boyut; i++) {
        int bulundu = 0;
        for (size_t j = 0; j < farkli_sayi; j++) {
            if (metin_esit_duyarsiz(liste->veri[i].bolum, bolumler[j])) {
                sayilar[j]++;
                bulundu = 1;
                break;
            }
        }
        if (!bulundu) {
            bolumler[farkli_sayi] = (char *)malloc(ALAN_UZUNLUK * sizeof(char));
            if (bolumler[farkli_sayi] == NULL) {
                fprintf(stderr, "Bellek hatasi!\n");
                for (size_t m = 0; m < farkli_sayi; m++) {
                    free(bolumler[m]);
                }
                free(bolumler);
                free(sayilar);
                return;
            }
            strncpy(bolumler[farkli_sayi], liste->veri[i].bolum, ALAN_UZUNLUK - 1);
            bolumler[farkli_sayi][ALAN_UZUNLUK - 1] = '\0';
            sayilar[farkli_sayi] = 1;
            farkli_sayi++;
        }
    }

    printf("\nBolumlere gore ogrenci sayisi:\n");
    for (size_t i = 0; i < farkli_sayi; i++) {
        printf("- %s : %d\n", bolumler[i], sayilar[i]);
    }
    printf("\nToplam %zu farkli bolum.\n", farkli_sayi);

    for (size_t i = 0; i < farkli_sayi; i++) {
        free(bolumler[i]);
    }
    free(bolumler);
    free(sayilar);
}

static void raporlama(const OgrenciListesi *liste) {
    printf("\n--- Raporlama ---\n");
    if (liste->boyut == 0) {
        printf("Listede ogrenci yok.\n");
        return;
    }

    printf("Toplam ogrenci sayisi: %zu\n", liste->boyut);
    bolum_raporu(liste);
}
