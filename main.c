#include <stdio.h>
#include <string.h>
#include <ctype.h> //char türünü kontrol eder

//İsimlendirmeler
#define MAX_KAYIT 1000
#define TEL_UZUNLUK 15

// Görüşme kayıtlarını tutan struct yapısı
typedef struct {
    char arayan[TEL_UZUNLUK];
    char aranan[TEL_UZUNLUK];
    double sure;
} Gorusme;

// Fonksiyon prototipleri
int telKontrol(const char *tel);
int dosyadanOku(const char *dosyaAdi, Gorusme *dizi, int maxKayit);
void analizYap(const Gorusme *dizi, int kayitSayisi, const char *arananTel,
               double *toplamArama, double *toplamAranma,
               char *enUzunTel, double *enUzunSure, int *gorusmeVar);

int main(void) {
    Gorusme kayitlar[MAX_KAYIT];
    char telefon[50];

    int kayitSayisi = dosyadanOku("santral.txt", kayitlar, MAX_KAYIT);
    if (kayitSayisi < 0) {
        return 1;
    }

    // Kampüse ait numara girilene kadar kullanıcıdan değer isteme
    while (1) {
        printf("Telefon numarasini giriniz: ");
        if (scanf("%49s", telefon) != 1) {
            return 1;
        }

        if (telKontrol(telefon)) {
            break;
        } else {
            printf("Hata!! Bu telefon numarasi kampuse ait degildir.\n");
        }
    }

    double toplamArama = 0.0;
    double toplamAranma = 0.0;
    double enUzunSure = 0.0;
    char enUzunTel[TEL_UZUNLUK] = "";
    int gorusmeVar = 0;

    analizYap(kayitlar, kayitSayisi, telefon,&toplamArama, &toplamAranma,
              enUzunTel, &enUzunSure, &gorusmeVar);

    printf("----------\n");
    if (gorusmeVar == 0) {
        printf("Bu telefon numarasi hic gorusme yapmamistir.\n");
    } else {
        printf("%s numarali telefon\n", telefon);
        printf("Toplam arama suresi : %.2f\n", toplamArama);
        printf("Toplam aranma suresi : %.2f\n", toplamAranma);
        printf("Bir defada en uzun sure konusulan telefon : %s (%.2f dk)\n",
               enUzunTel, enUzunSure);
    }

    return 0;
}

// Numaranin 031224666XX şeklinde olup olmadigini kontrol etme
int telKontrol(const char *tel) {
    const char *kampusOnEk = "031224666";

    if (tel == NULL || strlen(tel) != 11) {
        return 0;
    }

    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)*(tel + i))) {
            return 0;
        }
    }

    if (strncmp(tel,kampusOnEk,9) != 0) {
        return 0;
    }

    return 1;
}

// santral.txt dosyasindaki verileri diziye okuma
int dosyadanOku(const char *dosyaAdi, Gorusme *dizi, int maxKayit) {
    FILE *fp = fopen(dosyaAdi, "r");
    if (fp == NULL) {
        perror("santral.txt acilamadi");
        return -1;
    }

    int sayac = 0;
    while (sayac < maxKayit &&
           fscanf(fp,"%14s %14s %lf",
                  dizi[sayac].arayan,
                  dizi[sayac].aranan,
                  &dizi[sayac].sure) == 3) {
        sayac++;
    }

    fclose(fp);
    return sayac;
}

// Girilen numaranin arama,aranma sürelerini ve en uzun görüşmesini bulma
void analizYap(const Gorusme *dizi, int kayitSayisi, const char *arananTel,
               double *toplamArama, double *toplamAranma,
               char *enUzunTel, double *enUzunSure, int *gorusmeVar) {
    *toplamArama = 0.0;
    *toplamAranma = 0.0;
    *enUzunSure = -1.0;
    *gorusmeVar = 0;
    enUzunTel[0] = '\0';

    for (int i = 0; i < kayitSayisi; i++) {
        if (strcmp(dizi[i].arayan, arananTel) == 0) {
            *gorusmeVar = 1;
            *toplamArama += dizi[i].sure;

            if (dizi[i].sure > *enUzunSure) {
                *enUzunSure = dizi[i].sure;
                strcpy(enUzunTel, dizi[i].aranan);
            }
        } else if (strcmp(dizi[i].aranan, arananTel) == 0) {
            *gorusmeVar = 1;
            *toplamAranma += dizi[i].sure;

            if (dizi[i].sure > *enUzunSure) {
                *enUzunSure = dizi[i].sure;
                strcpy(enUzunTel, dizi[i].arayan);
            }
        }
    }
}