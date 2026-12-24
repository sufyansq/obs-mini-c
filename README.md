# OBS Mini — Öğrenci Bilgi Sistemi (C Programlama)

Atatürk Üniversitesi Mühendislik Fakültesi — Yazılım Mühendisliği  
**Ders:** Algoritma ve Programlamaya Giriş (Dönem Projesi)  
**Geliştirici:** Sufian Samih Abedalqader ALQATAWNA (`230710077`)  
**Teknoloji:** C11 (Standart C Kütüphanesi, harici bağımlılık yok)

C dilindeki temel yapıları — **`struct`, pointer, dinamik bellek yönetimi (`malloc` / `realloc` / `free`), modüler fonksiyonlar ve dosya işlemleri** — kullanarak geliştirilmiş, menü tabanlı ve hatalı girişlere dayanıklı konsol uygulamasıdır.

---

## Temel Özellikler (8 Menü İşlemi)

1. **Öğrenci Listele** — Tüm kayıtları öğrenci numarasına göre artan sırada (`qsort`) formatlı tablo halinde listeler.
2. **Öğrenci Ekle** — Pozitif ve benzersiz öğrenci numarası kontrolü yaparak yeni öğrenci ekler; boşluklu ad/soyad/bölüm girişlerini destekler.
3. **Öğrenci Sil** — Öğrenci numarasıyla kaydı bulur, kullanıcı onayı (`E/H`) alarak siler.
4. **Öğrenci Güncelle** — Mevcut ad, soyad ve bölüm bilgilerini numara üzerinden günceller.
5. **Öğrenci Ara** — Öğrenci numarasına veya ada göre (büyük/küçük harf duyarsız) arama yapar; eşleşme yoksa bilgilendirir.
6. **Raporlama** — Toplam öğrenci sayısını ve dinamik bellek (`malloc`/`free`) ile hesaplanan bölüm bazlı dağılımı gösterir.
7. **Kaydet** — Bellekteki güncel öğrenci listesini `ogrenci_kayitlari.txt` dosyasına yazar.
8. **Çıkış** — Değişiklikleri otomatik olarak dosyaya kaydeder, ayrılan dinamik belleği serbest bırakır ve programdan çıkar.

---

## Veri Dosyası Biçimi (`ogrenci_kayitlari.txt`)

Her satır bir öğrenciye karşılık gelir ve virgülle ayrılmış açık metin biçiminde saklanır (eski boşluklu format da geriye dönük uyumlu olarak okunur):

```text
numara, ad, soyad, bolum
```

Örnek:
```text
101, Sufian, ALQATAWNA, Yazilim Muhendisligi
102, Zeynep, KAYA, Elektrik Elektronik
103, Enes, YILMAZ, Bilgisayar Muhendisligi
```

---

## Kurulum ve Çalıştırma

Program `ogrenci_kayitlari.txt` dosyasını çalışma dizininden okuduğu için derleme ve çalıştırma işlemlerini **proje kök klasöründe** yapınız.

### Windows (PowerShell + MinGW / gcc)
```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o obs_mini.exe
.\obs_mini.exe
```

### Linux / macOS
```bash
make
./obs_mini
```

---

## Proje Klasör Yapısı

```text
obs-mini-c/
├── README.md
├── Makefile
├── .gitignore
├── ogrenci_kayitlari.txt                  # Örnek öğrenci kayıt dosyası
├── docs/
│   ├── OBS_Mini_Teknik_Raporu.pdf         # Mimari, düzeltilen hatalar ve test çıktıları
│   ├── OBS_Mini_Teknik_Raporu.docx        # Düzenlenebilir Word raporu
│   └── Term_Project_Mini_OBS.docx         # Orijinal dönem projesi yönergesi
└── src/
    └── main.c                             # Modüler C11 kaynak kodu (struct + malloc/realloc/free)
```

---

## Rapor ve Dokümantasyon

Projenin gereksinim analizini, fonksiyon tasarımını, dinamik bellek mimarisini ve doğrulama çıktılarını içeren teknik rapor [`docs/OBS_Mini_Teknik_Raporu.pdf`](docs/OBS_Mini_Teknik_Raporu.pdf) dosyasında yer almaktadır.
