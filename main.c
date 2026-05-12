#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KADRO_KAPASITESI 200
#define URETILECEK_OLAY 50000

typedef struct {
    int takimKodu;
    char takimAdi[20];
    int formaNo;
    char isim[50];
    char mevki;
    int oynuyorMu;
    int gol, asist, sut, isabetliSut, toplamPas, pas, kurtaris;
    float reyting;
} Futbolcu;

Futbolcu kadroDizisi[KADRO_KAPASITESI];
int toplamOyuncuSayisi = 0;

typedef struct { int dakika; int takimKodu; int formaNo; char olay[20]; } DiziOlayi;
struct cl_node { int dk; int t; int f; char olay[20]; struct cl_node * next; };
struct cl_node * cl_head = NULL;
struct q_node { int dk; char metin[100]; struct q_node * next; };
struct q_node * q_front = NULL; struct q_node * q_rear = NULL;
int q_count = 0;
struct s_node { int ind; struct s_node* next; };
struct Stack { struct s_node* top; };
struct MaxHeap { int *harr; int cap; int size; };

const char* takimIsmiGetir(int kod) {
    if(kod == 1) return "Trabzonspor";
    if(kod == 2) return "Fenerbahce";
    if(kod == 3) return "Galatasaray";
    if(kod == 4) return "Besiktas";
    return "Bilinmiyor";
}

void macKadrolariniListele(int t1, int t2) {
    printf("\n===================================================================\n");
    printf("                  MEVCUT MACIN AKTIF KADROLARI                     \n");
    printf("===================================================================\n");

    printf(">>> %s Kadrosu (Takim Kodu: %d):\n", takimIsmiGetir(t1), t1);
    for(int i=0; i<toplamOyuncuSayisi; i++) {
        if(kadroDizisi[i].takimKodu == t1 && kadroDizisi[i].oynuyorMu) {
            float hesap = 6.0 + (kadroDizisi[i].gol * 1.5) + (kadroDizisi[i].asist * 0.5) + (kadroDizisi[i].kurtaris * 0.4) + (kadroDizisi[i].isabetliSut * 0.1) + (kadroDizisi[i].pas * 0.01);
            kadroDizisi[i].reyting = (hesap > 10.0) ? 10.0 : hesap;

            printf(" Forma: %-2d | Mevki: %c | Reyting: %4.1f | Isim: %s\n", kadroDizisi[i].formaNo, kadroDizisi[i].mevki, kadroDizisi[i].reyting, kadroDizisi[i].isim);
        }
    }

    printf("\n>>> %s Kadrosu (Takim Kodu: %d):\n", takimIsmiGetir(t2), t2);
    for(int i=0; i<toplamOyuncuSayisi; i++) {
        if(kadroDizisi[i].takimKodu == t2 && kadroDizisi[i].oynuyorMu) {
            float hesap = 6.0 + (kadroDizisi[i].gol * 1.5) + (kadroDizisi[i].asist * 0.5) + (kadroDizisi[i].kurtaris * 0.4) + (kadroDizisi[i].isabetliSut * 0.1) + (kadroDizisi[i].pas * 0.01);
            kadroDizisi[i].reyting = (hesap > 10.0) ? 10.0 : hesap;

            printf(" Forma: %-2d | Mevki: %c | Reyting: %4.1f | Isim: %s\n", kadroDizisi[i].formaNo, kadroDizisi[i].mevki, kadroDizisi[i].reyting, kadroDizisi[i].isim);
        }
    }
    printf("===================================================================\n");
}

int oyuncuBul(int t, int f) {
    for (int i = 0; i < toplamOyuncuSayisi; i++)
        if (kadroDizisi[i].takimKodu == t && kadroDizisi[i].formaNo == f && kadroDizisi[i].oynuyorMu == 1)
            return i;
    return -1;
}

int takimKadroGecerliMi(int tKodu) {
    int aktif = 0, k = 0, d = 0, m = 0, f = 0;

    for (int i = 0; i < toplamOyuncuSayisi; i++) {
        if (kadroDizisi[i].takimKodu == tKodu && kadroDizisi[i].oynuyorMu == 1) {
            aktif++;
            if (kadroDizisi[i].mevki == 'K') k++;
            else if (kadroDizisi[i].mevki == 'D') d++;
            else if (kadroDizisi[i].mevki == 'M') m++;
            else if (kadroDizisi[i].mevki == 'F') f++;
        }
    }

    if (aktif != 11) {
        printf(">>> HATA: %s takiminin aktif oyuncu sayisi %d! (Tam 11 olmali)\n", takimIsmiGetir(tKodu), aktif);
        return 0;
    }

    if (k < 1) { printf(">>> HATA: %s takiminda en az 1 Kaleci (K) olmali!\n", takimIsmiGetir(tKodu)); return 0; }
    if (d < 1) { printf(">>> HATA: %s takiminda en az 1 Defans (D) olmali!\n", takimIsmiGetir(tKodu)); return 0; }
    if (m < 1) { printf(">>> HATA: %s takiminda en az 1 Orta Saha (M) olmali!\n", takimIsmiGetir(tKodu)); return 0; }
    if (f < 1) { printf(">>> HATA: %s takiminda en az 1 Forvet (F) olmali!\n", takimIsmiGetir(tKodu)); return 0; }

    return 1;
}

void oyuncuEkle(int tk, int fn, const char* isim, char mevki) {
    if (toplamOyuncuSayisi >= KADRO_KAPASITESI) {
        printf(">>> Hata: Kadro kapasitesi dolu!\n"); return;
    }
    if (oyuncuBul(tk, fn) != -1) {
        printf(">>> Hata: %s takiminda %d numarali oyuncu zaten var!\n", takimIsmiGetir(tk), fn); return;
    }
    kadroDizisi[toplamOyuncuSayisi].takimKodu = tk;
    strcpy(kadroDizisi[toplamOyuncuSayisi].takimAdi, takimIsmiGetir(tk));
    kadroDizisi[toplamOyuncuSayisi].formaNo = fn;
    strcpy(kadroDizisi[toplamOyuncuSayisi].isim, isim);
    kadroDizisi[toplamOyuncuSayisi].mevki = mevki;
    kadroDizisi[toplamOyuncuSayisi].oynuyorMu = 1;
    kadroDizisi[toplamOyuncuSayisi].gol = 0; kadroDizisi[toplamOyuncuSayisi].asist = 0;
    kadroDizisi[toplamOyuncuSayisi].sut = 0; kadroDizisi[toplamOyuncuSayisi].isabetliSut = 0;
    kadroDizisi[toplamOyuncuSayisi].toplamPas = 0; kadroDizisi[toplamOyuncuSayisi].pas = 0;
    kadroDizisi[toplamOyuncuSayisi].kurtaris = 0; kadroDizisi[toplamOyuncuSayisi].reyting = 6.0;
    toplamOyuncuSayisi++;
    printf(">>> Basarili: %s isimli oyuncu eklendi!\n", isim);
}

void oyuncuSil(int t, int f) {
    int i = oyuncuBul(t, f);
    if (i != -1) { kadroDizisi[i].oynuyorMu = 0; printf(">>> Basarili: %s kadrodan cikarildi.\n", kadroDizisi[i].isim); }
    else printf(">>> Hata: Oyuncu bulunamadi.\n");
}

void oyuncuGuncelle(int t, int f, int yeniGol, int yeniAsist) {
    int i = oyuncuBul(t, f);
    if (i != -1) { kadroDizisi[i].gol = yeniGol; kadroDizisi[i].asist = yeniAsist; printf(">>> Basarili: %s guncellendi.\n", kadroDizisi[i].isim); }
    else printf(">>> Hata: Oyuncu bulunamadi.\n");
}

void addFoot(int dk, int t, int f, const char* o){
    struct cl_node * n = (struct cl_node *) malloc(sizeof(struct cl_node));
    n->dk = dk; n->t = t; n->f = f; strcpy(n->olay, o);
    if(cl_head == NULL){ cl_head = n; cl_head->next = cl_head; }
    else {
        struct cl_node * temp = cl_head;
        while(temp->next != cl_head) temp = temp->next;
        temp->next = n; n->next = cl_head;
    }
}

void enqueue(int dk, const char* m) {
    struct q_node * n = (struct q_node*) malloc (sizeof(struct q_node));
    n->dk = dk; strcpy(n->metin, m); n->next = NULL;
    if(q_front == NULL) q_front = q_rear = n;
    else { q_rear->next = n; q_rear = n; }
    q_count++;
    if(q_count > 10) { struct q_node * t = q_front; q_front = q_front->next; free(t); q_count--; }
}

void push(struct Stack* s, int i) {
    struct s_node* n = (struct s_node*)malloc(sizeof(struct s_node));
    n->ind = i; n->next = s->top; s->top = n;
}

int pop(struct Stack* s) {
    if (s->top == NULL) return -1;
    struct s_node* t = s->top; int d = t->ind; s->top = s->top->next; free(t); return d;
}

struct MaxHeap* createMaxHeap(int c) {
    struct MaxHeap* h = (struct MaxHeap*)malloc(sizeof(struct MaxHeap));
    h->size = 0; h->cap = c; h->harr = (int*)malloc(c * sizeof(int)); return h;
}

void insertKey(struct MaxHeap* h, int ind) {
    int i = h->size++; h->harr[i] = ind;
    while (i != 0 && kadroDizisi[h->harr[(i-1)/2]].reyting < kadroDizisi[h->harr[i]].reyting) {
        int t = h->harr[i]; h->harr[i] = h->harr[(i-1)/2]; h->harr[(i-1)/2] = t; i = (i-1)/2;
    }
}

void MaxHeapify(struct MaxHeap* h, int i) {
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    int largest = i;

    if (l < h->size && kadroDizisi[h->harr[l]].reyting > kadroDizisi[h->harr[largest]].reyting)
        largest = l;
    if (r < h->size && kadroDizisi[h->harr[r]].reyting > kadroDizisi[h->harr[largest]].reyting)
        largest = r;

    if (largest != i) {
        int temp = h->harr[i];
        h->harr[i] = h->harr[largest];
        h->harr[largest] = temp;
        MaxHeapify(h, largest);
    }
}

int extractMax(struct MaxHeap* h) {
    if (h->size <= 0) return -1;
    if (h->size == 1) { h->size--; return h->harr[0]; }

    int root = h->harr[0];
    h->harr[0] = h->harr[h->size - 1];
    h->size--;
    MaxHeapify(h, 0);

    return root;
}

void kadroYukle() {
    FILE *f = fopen("kadro.csv", "r");
    if (!f) { printf("Hata: kadro.csv dosyasi bulunamadi!\n"); return; }
    char s[150];
    while (fgets(s, 150, f) && toplamOyuncuSayisi < KADRO_KAPASITESI) {
        char *tk = strtok(s, ","); char *fn = strtok(NULL, ",");
        char *mv = strtok(NULL, ","); char *dr = strtok(NULL, ","); char *is = strtok(NULL, "\n");
        if (tk && is) {
            int t = atoi(tk);
            kadroDizisi[toplamOyuncuSayisi].takimKodu = t;
            kadroDizisi[toplamOyuncuSayisi].formaNo = atoi(fn);
            kadroDizisi[toplamOyuncuSayisi].mevki = mv[0];
            kadroDizisi[toplamOyuncuSayisi].oynuyorMu = 1;
            strcpy(kadroDizisi[toplamOyuncuSayisi].isim, is);
            strcpy(kadroDizisi[toplamOyuncuSayisi].takimAdi, takimIsmiGetir(t));

            kadroDizisi[toplamOyuncuSayisi].gol = 0; kadroDizisi[toplamOyuncuSayisi].asist = 0;
            kadroDizisi[toplamOyuncuSayisi].sut = 0; kadroDizisi[toplamOyuncuSayisi].isabetliSut = 0;
            kadroDizisi[toplamOyuncuSayisi].toplamPas = 0; kadroDizisi[toplamOyuncuSayisi].pas = 0;
            kadroDizisi[toplamOyuncuSayisi].kurtaris = 0; kadroDizisi[toplamOyuncuSayisi].reyting = 6.0;
            toplamOyuncuSayisi++;
        }
    }
    fclose(f);
}

void macVerileriniSifirla() {
    if (cl_head != NULL) {
        struct cl_node *curr = cl_head->next;
        while (curr != cl_head) {
            struct cl_node *silinecek = curr;
            curr = curr->next;
            free(silinecek);
        }
        free(cl_head);
        cl_head = NULL;
    }
    while (q_front != NULL) {
        struct q_node *temp = q_front;
        q_front = q_front->next;
        free(temp);
    }
    q_rear = NULL;
    q_count = 0;

    for (int i = 0; i < toplamOyuncuSayisi; i++) {
        kadroDizisi[i].gol = 0; kadroDizisi[i].asist = 0;
        kadroDizisi[i].sut = 0; kadroDizisi[i].isabetliSut = 0;
        kadroDizisi[i].toplamPas = 0; kadroDizisi[i].pas = 0;
        kadroDizisi[i].kurtaris = 0; kadroDizisi[i].reyting = 6.0;
    }
}

void macOynaKronolojik(int adet, int t1, int t2) {
    int sahayaCikanlar[KADRO_KAPASITESI];
    int sahayaCikanSayisi = 0;

    int kaleci1_idx = -1;
    int kaleci2_idx = -1;

    for(int i=0; i<toplamOyuncuSayisi; i++) {
        if((kadroDizisi[i].takimKodu == t1 || kadroDizisi[i].takimKodu == t2) && kadroDizisi[i].oynuyorMu) {
            sahayaCikanlar[sahayaCikanSayisi++] = i;
            if(kadroDizisi[i].mevki == 'K') {
                if(kadroDizisi[i].takimKodu == t1) kaleci1_idx = i;
                else if(kadroDizisi[i].takimKodu == t2) kaleci2_idx = i;
            }
        }
    }
    if(sahayaCikanSayisi == 0) return;

    int olayBasina = adet / 90;

    for (int dk = 1; dk <= 90; dk++) {
        for (int j = 0; j < olayBasina; j++) {
            int rastgeleIndeks = rand() % sahayaCikanSayisi;
            int i = sahayaCikanlar[rastgeleIndeks];

            int z = rand() % 10000;

            if (z < 6 && kadroDizisi[i].mevki != 'K') {
                kadroDizisi[i].sut++;
                addFoot(dk, kadroDizisi[i].takimKodu, kadroDizisi[i].formaNo, "Sut");

                if (rand() % 100 < 40) {
                    kadroDizisi[i].isabetliSut++;

                    if(rand() % 100 < 30) {
                        kadroDizisi[i].gol++;
                        addFoot(dk, kadroDizisi[i].takimKodu, kadroDizisi[i].formaNo, "Gol");

                        if (rand() % 100 < 75) {
                            int takimArkadasiIndeksleri[11];
                            int arkadasSayisi = 0;
                            for (int x = 0; x < sahayaCikanSayisi; x++) {
                                int aday = sahayaCikanlar[x];
                                if (kadroDizisi[aday].takimKodu == kadroDizisi[i].takimKodu && aday != i) {
                                    takimArkadasiIndeksleri[arkadasSayisi++] = aday;
                                }
                            }
                            if (arkadasSayisi > 0) {
                                int secilenAsistci = takimArkadasiIndeksleri[rand() % arkadasSayisi];
                                kadroDizisi[secilenAsistci].asist++;
                            }
                        }

                        char msg[100]; sprintf(msg, "%s GOL ATTI!", kadroDizisi[i].isim);
                        enqueue(dk, msg);

                    } else {
                        int karsiKaleci = (kadroDizisi[i].takimKodu == t1) ? kaleci2_idx : kaleci1_idx;
                        if(karsiKaleci != -1) {
                            kadroDizisi[karsiKaleci].kurtaris++;
                            addFoot(dk, kadroDizisi[karsiKaleci].takimKodu, kadroDizisi[karsiKaleci].formaNo, "Kurtaris");
                        }
                    }
                }
            }
            else if (z >= 6 && z < 200 && kadroDizisi[i].mevki != 'K') {
                kadroDizisi[i].toplamPas++;
                if (rand() % 100 < 85) {
                    kadroDizisi[i].pas++;
                    addFoot(dk, kadroDizisi[i].takimKodu, kadroDizisi[i].formaNo, "Isabetli Pas");
                } else {
                    addFoot(dk, kadroDizisi[i].takimKodu, kadroDizisi[i].formaNo, "Hatali Pas");
                }
            }
            else {
                addFoot(dk, kadroDizisi[i].takimKodu, kadroDizisi[i].formaNo, "Top Calma / Kosu");
            }
        }
    }
}

void ozetVeSkorGoster(int t1, int t2) {
    int s1 = 0, s2 = 0, ozetCayi = 0;
    struct cl_node *t = cl_head;
    printf("\n======================================================\n");
    printf("   MACIN KRITIK ANLARI (ILK 10 GOL - KRONOLOJIK)     \n");
    printf("======================================================\n");
    if(t) {
        do {
            if (strcmp(t->olay, "Gol") == 0 && (t->t == t1 || t->t == t2)) {
                int i = oyuncuBul(t->t, t->f);
                if (i != -1 && ozetCayi < 10) {
                    printf("[%02d. Dk] GOL! %-20s (%s)\n", t->dk, kadroDizisi[i].isim, kadroDizisi[i].takimAdi);
                    ozetCayi++;
                }
                if (t->t == t1) s1++; else if (t->t == t2) s2++;
            }
            t = t->next;
        } while (t != cl_head);
    }
    if(ozetCayi == 0) printf("Mac boyunca gol sesi cikmadi.\n");
    printf("======================================================\n");
    printf("                FINAL MAC SKORU                       \n");
    printf("        %s %d - %d %s                \n", takimIsmiGetir(t1), s1, s2, takimIsmiGetir(t2));
    printf("======================================================\n");
}

void takimIstatistikleriniGoster(int t1, int t2) {
    int t1_sut = 0, t1_isut = 0, t1_tpas = 0, t1_pas = 0, t1_gol = 0, t1_kur = 0, t1_asist = 0;
    int t2_sut = 0, t2_isut = 0, t2_tpas = 0, t2_pas = 0, t2_gol = 0, t2_kur = 0, t2_asist = 0;

    for (int i = 0; i < toplamOyuncuSayisi; i++) {
        if (kadroDizisi[i].takimKodu == t1) {
            t1_sut += kadroDizisi[i].sut;
            t1_isut += kadroDizisi[i].isabetliSut;
            t1_tpas += kadroDizisi[i].toplamPas;
            t1_pas += kadroDizisi[i].pas;
            t1_gol += kadroDizisi[i].gol;
            t1_kur += kadroDizisi[i].kurtaris;
            t1_asist += kadroDizisi[i].asist;
        }
        else if (kadroDizisi[i].takimKodu == t2) {
            t2_sut += kadroDizisi[i].sut;
            t2_isut += kadroDizisi[i].isabetliSut;
            t2_tpas += kadroDizisi[i].toplamPas;
            t2_pas += kadroDizisi[i].pas;
            t2_gol += kadroDizisi[i].gol;
            t2_kur += kadroDizisi[i].kurtaris;
            t2_asist += kadroDizisi[i].asist;
        }
    }

    printf("\n=================================================================\n");
    printf("                  TAKIM KARSI-KARSIYA ANALIZI                    \n");
    printf("=================================================================\n");
    printf(" ISTATISTIK       | %-20s | %-20s \n", takimIsmiGetir(t1), takimIsmiGetir(t2));
    printf("------------------|----------------------|-----------------------\n");
    printf(" Toplam Gol       |          %2d          |          %2d          \n", t1_gol, t2_gol);
    printf(" Toplam Asist     |          %2d          |          %2d          \n", t1_asist, t2_asist);
    printf(" Toplam Sut       |          %2d          |          %2d          \n", t1_sut, t2_sut);
    printf(" Isabetli Sut     |          %2d          |          %2d          \n", t1_isut, t2_isut);
    printf(" Toplam Pas       |         %3d          |         %3d          \n", t1_tpas, t2_tpas);
    printf(" Isabetli Pas     |         %3d          |         %3d          \n", t1_pas, t2_pas);
    printf(" Kaleci Kurtarisi |          %2d          |          %2d          \n", t1_kur, t2_kur);
    printf("=================================================================\n");
}

void performansTestiniBaslat() {
    int testBoyutlari[] = {1000, 10000, 50000};
    clock_t basla, bitir; double sureDizi, sureListe;
    printf("\n=================================================================================\n");
    printf("   PERFORMANS ANALIZI: KUCUK, ORTA VE BUYUK VERI KUMELERI (YONERGE MADDE 6)      \n");
    printf("=================================================================================\n");
    printf(" Veri Boyutu  | Dizi (Array) Ekleme Suresi   | Bagli Liste Ekleme Suresi     \n");
    printf("--------------|------------------------------|------------------------------\n");
    for(int i = 0; i < 3; i++) {
        int N = testBoyutlari[i];

        basla = clock();
        DiziOlayi* testDizisi = (DiziOlayi*)malloc(N * sizeof(DiziOlayi));
        for(int j=0; j<N; j++) testDizisi[j].dakika = j;
        bitir = clock();
        sureDizi = ((double)(bitir - basla)) / CLOCKS_PER_SEC;

        basla = clock();
        struct cl_node* testHead = NULL;
        for(int j=0; j<N; j++) {
            struct cl_node* n = (struct cl_node*)malloc(sizeof(struct cl_node)); n->dk = j;
            if(!testHead) { testHead = n; n->next = testHead; }
            else { struct cl_node* temp = testHead; while(temp->next != testHead) temp = temp->next; temp->next = n; n->next = testHead; }
        }
        bitir = clock();
        sureListe = ((double)(bitir - basla)) / CLOCKS_PER_SEC;

        printf(" %-12d | %f sn             | %f sn             \n", N, sureDizi, sureListe);
        free(testDizisi);

        if(testHead) {
            struct cl_node* curr = testHead->next;
            while(curr != testHead) { struct cl_node* sil = curr; curr = curr->next; free(sil); }
            free(testHead);
        }
    }
    printf("=================================================================================\n");
}

int main() {
    struct Stack* s = (struct Stack*)malloc(sizeof(struct Stack)); s->top = NULL;
    int sec;
    srand(time(NULL));

    printf(">> Sistem baslatiliyor. Kadrolar yukleniyor...\n");
    kadroYukle();

    int secilenTakim1 = (rand() % 4) + 1;
    int secilenTakim2;
    do { secilenTakim2 = (rand() % 4) + 1; } while (secilenTakim1 == secilenTakim2);

    printf("\n>>> SISTEM BASLATILDI. ILK MAC KURASI CEKILIYOR...\n");
    printf(">>> %s VS %s\n", takimIsmiGetir(secilenTakim1), takimIsmiGetir(secilenTakim2));

    if(!takimKadroGecerliMi(secilenTakim1) || !takimKadroGecerliMi(secilenTakim2)) {
        printf(">>> Mac IPTAL EDILDI! Lutfen menuden kadrolari duzenleyip yeni kura cekin.\n");
    } else {
        macOynaKronolojik(URETILECEK_OLAY, secilenTakim1, secilenTakim2);
        ozetVeSkorGoster(secilenTakim1, secilenTakim2);
    }

    do {
        printf("\n--- ANALIZ VE YONETIM MENUSU ---\n");
        printf("[1] Mevcut Mac Ozetini Gor (%s vs %s)\n", takimIsmiGetir(secilenTakim1), takimIsmiGetir(secilenTakim2));
        printf("[2] Oyuncu Ara (Sadece Bu Mac Icin)\n");
        printf("[3] Yeni Oyuncu Ekle (Tum Takimlar)\n");
        printf("[4] Oyuncu Bilgisi Guncelle (Tum Takimlar)\n");
        printf("[5] Oyuncu Sil (Tum Takimlar)\n");
        printf("[6] Takim Istatistiklerini Karsilastir\n");
        printf("[7] Macin Yildizlari (Heap - Ilk 5)\n");
        printf("[8] Performans Analizi (Zorunlu Test)\n");
        printf("[9] YENI MAC SIMULE ET (Kura Cek)\n");
        printf("[0] Cikis\nSecim: ");

        if(scanf("%d", &sec) != 1) { while(getchar() != '\n'); sec = -1; }

        switch(sec) {
            case 1: ozetVeSkorGoster(secilenTakim1, secilenTakim2); break;

            case 2: {
                macKadrolariniListele(secilenTakim1, secilenTakim2);
                int tk, fn;
                printf("\nTakim Kodu(Sadece %d veya %d) ve Forma No Girin: ", secilenTakim1, secilenTakim2);
                scanf("%d %d", &tk, &fn);

                if(tk != secilenTakim1 && tk != secilenTakim2) {
                    printf(">>> HATA: Secilen takim (%s) bu macta oynamiyor!\n", takimIsmiGetir(tk));
                    break;
                }

                int i = oyuncuBul(tk, fn);
                if(i != -1) {
                    printf("\n--- OYUNCU KARTI ---\nIsim: %-15s | Mevki: %c\nGol: %d | Asist: %d | Toplam Pas: %d | Isab. Pas: %d | Sut: %d | Isab. Sut: %d\n",
                           kadroDizisi[i].isim, kadroDizisi[i].mevki, kadroDizisi[i].gol, kadroDizisi[i].asist, kadroDizisi[i].toplamPas, kadroDizisi[i].pas, kadroDizisi[i].sut, kadroDizisi[i].isabetliSut);
                    push(s, i);
                } else printf(">>> Hata: Oyuncu bulunamadi.\n");
                break;
            }

            case 3: {
                int tk, fn; char isim[50]; char mevki;
                printf("\nTakim Kodu (1:TS, 2:FB, 3:GS, 4:BJK): "); scanf("%d", &tk);
                printf("Forma No: "); scanf("%d", &fn);
                printf("Oyuncu Ismi (Bosluksuz, orn: Arda_Guler): "); scanf("%s", isim);
                printf("Mevki (K/D/M/F): "); scanf(" %c", &mevki);
                oyuncuEkle(tk, fn, isim, mevki); break;
            }

            case 4: {
                int tk, fn, g, a;
                printf("\nGuncellenecek Takim Kodu (1-4), Forma No, Yeni Gol, Yeni Asist Giriniz: ");
                scanf("%d %d %d %d", &tk, &fn, &g, &a);
                oyuncuGuncelle(tk, fn, g, a); break;
            }

            case 5: {
                int tk, fn;
                printf("\nSilinecek Takim Kodu (1-4) ve Forma No Giriniz: ");
                scanf("%d %d", &tk, &fn);
                oyuncuSil(tk, fn); break;
            }

            case 6: takimIstatistikleriniGoster(secilenTakim1, secilenTakim2); break;

            case 7: {
                struct MaxHeap* h = createMaxHeap(200);
                for(int j=0; j<toplamOyuncuSayisi; j++) {
                    if(kadroDizisi[j].oynuyorMu && (kadroDizisi[j].takimKodu == secilenTakim1 || kadroDizisi[j].takimKodu == secilenTakim2)) {
                        float hesap = 6.0 + (kadroDizisi[j].gol * 1.5) + (kadroDizisi[j].asist * 0.5) + (kadroDizisi[j].kurtaris * 0.4) + (kadroDizisi[j].isabetliSut * 0.1) + (kadroDizisi[j].pas * 0.01);
                        kadroDizisi[j].reyting = (hesap > 10.0) ? 10.0 : hesap;
                        insertKey(h, j);
                    }
                }
                printf("\n--- MACIN YILDIZLARI (ILK 5) ---\n");
                for(int k=1; k<=5; k++) {
                    int idx = extractMax(h);
                    if(idx != -1) printf("%d. %-18s (%.1f)\n", k, kadroDizisi[idx].isim, kadroDizisi[idx].reyting);
                }
                free(h->harr); free(h); break;
            }

            case 8: performansTestiniBaslat(); break;

            case 9: {
                printf("\n>>> Eski mac verileri temizleniyor...\n");
                macVerileriniSifirla();

                secilenTakim1 = (rand() % 4) + 1;
                do { secilenTakim2 = (rand() % 4) + 1; } while (secilenTakim1 == secilenTakim2);

                printf(">>> YENI KURA CEKILDI: %s VS %s\n", takimIsmiGetir(secilenTakim1), takimIsmiGetir(secilenTakim2));

                if(!takimKadroGecerliMi(secilenTakim1) || !takimKadroGecerliMi(secilenTakim2)) {
                    printf(">>> Mac IPTAL EDILDI! Lutfen menuden kadrolari duzenleyip tekrar kura cekin.\n");
                } else {
                    printf(">>> Mac oynaniyor...\n");
                    macOynaKronolojik(URETILECEK_OLAY, secilenTakim1, secilenTakim2);
                    ozetVeSkorGoster(secilenTakim1, secilenTakim2);
                }
                break;
            }
            
            case 0: printf("Sistem kapatiliyor...\n"); break;
            default: printf("Gecersiz secim!\n");
        }
    } while(sec != 0);
    return 0;
}