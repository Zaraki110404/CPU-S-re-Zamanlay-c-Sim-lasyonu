#include <stdio.h>

/* Grup Uyesi 1: Gantt blogunu yazar, sayaclari tutar veya sifirlar. */
void gantt(int p, int bas, int son, int *baglam) {
    static int blok = 0;
    static int onceki = 0;
    if (p == -1) {
        blok = 0;
        onceki = 0;
        *baglam = 0;
        return;
    }
    if (blok % 6 == 0 && blok != 0) printf("\n");
    if (p == 0) printf("[BOS %d-%d] ", bas, son);
    else {
        printf("[P%d %d-%d] ", p, bas, son);
        if (onceki != 0 && onceki != p) (*baglam)++;
        onceki = p;
    }
    blok++;
}

/* Grup Uyesi 1: Bitmemis sureclerin en erken gelis zamanina ilerler. */
void bosta(int n, int gelis[], int kalan[], int *saat, int *baglam) {
    int i, erken = -1;
    for (i = 0; i < n; i++) {
        if (kalan[i] > 0 && (erken == -1 || gelis[i] < erken))
            erken = gelis[i];
    }
    gantt(0, *saat, erken, baglam);
    *saat = erken;
}

/* Grup Uyesi 2: Her algoritma icin calisma verilerini sifirlar. */
void sifirla(int n, int cpu[], int kalan[], int bitis[], int *baglam) {
    int i;
    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitis[i] = 0;
    }
    gantt(-1, 0, 0, baglam);
}

/* Grup Uyesi 1: FCFS ile surecleri gelis ve numara sirasinda bitirir. */
void fcfs(int n, int gelis[], int kalan[], int bitis[], int *baglam) {
    int saat = 0, tamam = 0, i, sec;
    while (tamam < n) {
        sec = -1;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && (sec == -1 || gelis[i] < gelis[sec]))
                sec = i;
        }
        if (gelis[sec] > saat) bosta(n, gelis, kalan, &saat, baglam);
        gantt(sec + 1, saat, saat + kalan[sec], baglam);
        saat += kalan[sec];
        kalan[sec] = 0;
        bitis[sec] = saat;
        tamam++;
    }
}

/* Grup Uyesi 2: Kesintisiz SJF ile hazir en kisa sureci bitirir. */
void sjf(int n, int gelis[], int kalan[], int bitis[], int *baglam) {
    int saat = 0, tamam = 0, i, sec;
    while (tamam < n) {
        sec = -1;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                if (sec == -1 || kalan[i] < kalan[sec] ||
                    (kalan[i] == kalan[sec] && gelis[i] < gelis[sec]))
                    sec = i;
            }
        }
        if (sec == -1) bosta(n, gelis, kalan, &saat, baglam);
        else {
            gantt(sec + 1, saat, saat + kalan[sec], baglam);
            saat += kalan[sec];
            kalan[sec] = 0;
            bitis[sec] = saat;
            tamam++;
        }
    }
}

/* Grup Uyesi 3: Tur tabanli Round Robin zamanlamasini yapar. */
void round_robin(int n, int gelis[], int kalan[], int bitis[],
                 int zaman_dilimi, int *baglam) {
    int saat = 0, tamam = 0, i, sure, calisti;
    while (tamam < n) {
        calisti = 0;
        for (i = 0; i < n; i++) {
            if (gelis[i] <= saat && kalan[i] > 0) {
                sure = zaman_dilimi;
                if (kalan[i] < sure) sure = kalan[i];
                gantt(i + 1, saat, saat + sure, baglam);
                saat += sure;
                kalan[i] -= sure;
                calisti = 1;
                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    tamam++;
                }
            }
        }
        if (calisti == 0) bosta(n, gelis, kalan, &saat, baglam);
    }
}

/* Grup Uyesi 3: Sonuc tablosunu yazar ve iki ortalamayi adresle verir. */
void ortalamalar(int n, int gelis[], int cpu[], int bitis[],
                 double *ort_bekleme, double *ort_donus) {
    int i, donus, bekleme;
    double toplam_b = 0, toplam_d = 0;
    printf("\n\nNo\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 0; i < n; i++) {
        donus = bitis[i] - gelis[i];
        bekleme = donus - cpu[i];
        toplam_b += bekleme;
        toplam_d += donus;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i+1, gelis[i], cpu[i],
               bitis[i], donus, bekleme);
    }
    *ort_bekleme = toplam_b / n;
    *ort_donus = toplam_d / n;
}

/* Grup Uyesi 3: Algoritmanin sonuc tablosunu ve ozetini yazdirir. */
void sonuc(int n, int gelis[], int cpu[], int bitis[], int baglam,
           double *ort_bekleme) {
    double ort_donus;
    ortalamalar(n, gelis, cpu, bitis, ort_bekleme, &ort_donus);
    printf("Ortalama bekleme: %.2f\n", *ort_bekleme);
    printf("Ortalama donus: %.2f\n", ort_donus);
    printf("Baglam degisimi: %d\n", baglam);
}

/* Tum grup uyeleri: Ortalamalari karsilastirir ve ilk en dusugu secer. */
void karsilastir(double f, double s, double r) {
    printf("\nFCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n", f, s, r);
    if (f <= s && f <= r) printf("En dusuk: FCFS\n");
    else if (s <= r) printf("En dusuk: SJF\n");
    else printf("En dusuk: Round Robin\n");
}

/* Tum grup uyeleri: Girdileri bir kez alir ve uc algoritmayi calistirir. */
int main(void) {
    int n, i, zaman_dilimi, baglam;
    double f, s, r;
    printf("Surec sayisi: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;
    int gelis[n], cpu[n], kalan[n], bitis[n];
    for (i = 0; i < n; i++) {
        printf("P%d gelis zamani ve CPU suresi: ", i+1);
        if (scanf("%d%d", &gelis[i], &cpu[i]) != 2 ||
            gelis[i] < 0 || cpu[i] <= 0) return 1;
    }
    printf("Zaman dilimi: ");
    if (scanf("%d", &zaman_dilimi) != 1 || zaman_dilimi <= 0) return 1;

    sifirla(n, cpu, kalan, bitis, &baglam);
    printf("\nFCFS\n");
    fcfs(n, gelis, kalan, bitis, &baglam);
    sonuc(n, gelis, cpu, bitis, baglam, &f);

    sifirla(n, cpu, kalan, bitis, &baglam);
    printf("\nSJF\n");
    sjf(n, gelis, kalan, bitis, &baglam);
    sonuc(n, gelis, cpu, bitis, baglam, &s);

    sifirla(n, cpu, kalan, bitis, &baglam);
    printf("\nRound Robin\n");
    round_robin(n, gelis, kalan, bitis, zaman_dilimi, &baglam);
    sonuc(n, gelis, cpu, bitis, baglam, &r);
    karsilastir(f, s, r);
    return 0;
}
