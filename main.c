#include <stdio.h>

#define MAX_TARIF 10
#define MAX_YORUM 5


struct Tarif {
    char ad[100];
    char kategori[20];
    char malzemeler[200];
    char adimlar[300];
    char yorumlar[MAX_YORUM][200];
    int yorumSayisi;
};


struct Tarif tarifler[MAX_TARIF];
int tarifSayisi = 0;


void tarifEkle();
void tarifListele();
void yorumYap();

int main() {
    int secim;

    while (1) {
        printf("\nYemek Tarifleri Platformu\n");
        printf("1. Tarif Ekle\n");
        printf("2. Tarifleri Listele\n");
        printf("3. Yorum Yap\n");
        printf("4. Cikis\n");
        printf("Seciminizi yapin: ");
        scanf("%d", &secim);

        if (secim == 1) {
            tarifEkle();
        } else if (secim == 2) {
            tarifListele();
        } else if (secim == 3) {
            yorumYap();
        } else if (secim == 4) {

        } else {
            printf("Gecersiz secim!yeniden secin.\n");
        }
    }

    return 0;
}


void tarifEkle() {
    if (tarifSayisi >= MAX_TARIF) {
        printf("Daha fazla tarif eklenemez.\n");
        return;
    }

    struct Tarif yeniTarif;

    printf("Tarif Adi: ");
    getchar();
    fgets(yeniTarif.ad, 100, stdin);

    printf("Kategori: ");
    fgets(yeniTarif.kategori, 20, stdin);

    printf("Malzemeler: ");
    fgets(yeniTarif.malzemeler, 200, stdin);

    printf("Adimlar: ");
    fgets(yeniTarif.adimlar, 300, stdin);

    yeniTarif.yorumSayisi = 0;

    tarifler[tarifSayisi] = yeniTarif;
    tarifSayisi++;

    printf("Tarif basariyla eklendi.\n");
}


void tarifListele() {
    if (tarifSayisi == 0) {
        printf("Henuz tarif yok.\n");
        return;
    }

    for (int i = 0; i < tarifSayisi; i++) {
        printf("\nTarif #%d:\n", i + 1);
        printf("Ad: %s", tarifler[i].ad);
        printf("Kategori: %s", tarifler[i].kategori);
        printf("Malzemeler: %s", tarifler[i].malzemeler);
        printf("Adimlar: %s", tarifler[i].adimlar);

        if (tarifler[i].yorumSayisi == 0) {
            printf("Henuz yorum yapilmamis.\n");
        } else {
            printf("Yorumlar:\n");
            for (int j = 0; j < tarifler[i].yorumSayisi; j++) {
                printf("- %s\n", tarifler[i].yorumlar[j]);
            }
        }
    }
}


void yorumYap() {
    int id;
    printf("Yorum yapmak istediginiz tarif numarasini girin (1-%d): ", tarifSayisi);
    scanf("%d", &id);

    if (id < 1 || id > tarifSayisi) {
        printf("Geçersiz tarif numarasý.\n");
        return;
    }

    getchar();
    printf("Yorumunuzu girin: ");
    char yorum[200];
    fgets(yorum, 200, stdin);

    if (tarifler[id - 1].yorumSayisi < MAX_YORUM) {
        strcpy(tarifler[id - 1].yorumlar[tarifler[id - 1].yorumSayisi], yorum);
        tarifler[id - 1].yorumSayisi++;
        printf("Yorum basariyla eklendi.\n");
    } else {
        printf("Bu tarife daha fazla yorum eklenemez.\n");
    }
}


