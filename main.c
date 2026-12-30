#include <stdio.h>

#define MAX 100

// telefon bilgilerini tutan struct
typedef struct {
    char marka[50];
    char model[50];
    double fiyat;
} Telefon;

// ortalamaya en yakin telefonun adresini donduren fonksiyon
Telefon *en_yakin_bul(Telefon *dizi, int n, double ort) {
    Telefon *p = dizi;
    Telefon *en_yakin = dizi;

    double min_fark = p->fiyat - ort;
    if (min_fark < 0) {
        min_fark = -min_fark; // mutlak deger
    }

    for (int i = 1; i < n; i++) {
        p++; // bir sonraki telefona gec

        double fark = p->fiyat - ort;
        if (fark < 0) {
            fark = -fark;
        }

        if (fark < min_fark) {
            min_fark = fark;
            en_yakin = p;
        }
    }

    return en_yakin;
}

int main() {
    FILE *fp = fopen("fiyat.txt", "r");
    if (fp == NULL) {
        printf("Dosya yok!\n");
        return 1;
    }

    Telefon tel[MAX];
    Telefon *p = tel;
    int sayac = 0;
    double top = 0;

    // dosyadan marka model fiyat okuma
    while (sayac < MAX && fscanf(fp, "%49s %49s %lf", p->marka, p->model, &p->fiyat) == 3) {
        top += p->fiyat;
        p++;
        sayac++;
    }
    fclose(fp);

    if (sayac == 0) {
        printf("Dosyada veri yok!\n");
        return 1;
    }

    double ort = top / sayac;

    // pointer ile en yakın telefonu bul
    Telefon *sonuc = en_yakin_bul(tel, sayac, ort);

    FILE *cikti = fopen("oneri.txt", "w");
    if (cikti == NULL) {
        printf("oneri.txt olusturulamadi!\n");
        return 1;
    }

    fprintf(cikti, "Ortalama Fiyat: %.2f\n", ort);
    fprintf(cikti, "Onerilen Telefon: %s %s - %.2f\n", sonuc->marka, sonuc->model, sonuc->fiyat);

    fclose(cikti);
    printf("Tamamlandi, sonuc oneri.txt dosyasina yazildi.\n");

    return 0;
}