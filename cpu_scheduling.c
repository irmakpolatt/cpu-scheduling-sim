#include <stdio.h>
#include <string.h>

#define N 4
#define QUANTUM 3
#define MAXG 50

typedef struct {
    char ad[4];
    int varis;
    int sure;
} Surec;

typedef struct {
    int idx;      /* surec numarasi */
    int bas;      /* baslangic */
    int bit;      /* bitis */
} Dilim;

Surec surecler[N] = {{"P1", 0, 8}, {"P2", 1, 4}, {"P3", 2, 9}, {"P4", 3, 5}};

/* Sonuclari yazdirir, ortalama bekleme suresini dondurur */
double rapor(const char *isim, int bitis[], Dilim gantt[], int gs) {
    int i, top_d = 0, top_b = 0;
    printf("\n=== %s ===\n", isim);
    printf("Gantt: ");
    for (i = 0; i < gs; i++) {
        if (i > 0) printf(" > ");
        printf("%s(%d-%d)", surecler[gantt[i].idx].ad, gantt[i].bas, gantt[i].bit);
    }
    printf("\n%-6s%6s%7s%9s\n", "Surec", "Bitis", "Donus", "Bekleme");
    for (i = 0; i < N; i++) {
        int donus = bitis[i] - surecler[i].varis;
        int bekleme = donus - surecler[i].sure;
        top_d += donus;
        top_b += bekleme;
        printf("%-6s%6d%7d%9d\n", surecler[i].ad, bitis[i], donus, bekleme);
    }
    printf("Ort. donus suresi: %.2f | Ort. bekleme suresi: %.2f\n",
           (double)top_d / N, (double)top_b / N);
    return (double)top_b / N;
}

/* FCFS: varis sirasina gore calistir (surecler zaten varis sirasina gore dizili) */
double fcfs(void) {
    int bitis[N], gs = 0, t = 0, i;
    Dilim gantt[MAXG];
    for (i = 0; i < N; i++) {
        if (t < surecler[i].varis) t = surecler[i].varis;
        gantt[gs].idx = i; gantt[gs].bas = t;
        t += surecler[i].sure;
        gantt[gs].bit = t; gs++;
        bitis[i] = t;
    }
    return rapor("FCFS", bitis, gantt, gs);
}

/* SJF: hazir olanlar arasindan en kisa sureli olani sec */
double sjf(void) {
    int bitis[N], bitti[N] = {0}, gs = 0, t = 0, biten = 0, i;
    Dilim gantt[MAXG];
    while (biten < N) {
        int sec = -1;
        for (i = 0; i < N; i++)
            if (!bitti[i] && surecler[i].varis <= t &&
                (sec == -1 || surecler[i].sure < surecler[sec].sure))
                sec = i;
        if (sec == -1) { t++; continue; }
        gantt[gs].idx = sec; gantt[gs].bas = t;
        t += surecler[sec].sure;
        gantt[gs].bit = t; gs++;
        bitis[sec] = t; bitti[sec] = 1; biten++;
    }
    return rapor("SJF", bitis, gantt, gs);
}

/* Round Robin: her surec en fazla QUANTUM kadar calisir, sonra kuyrugun sonuna gecer */
double round_robin(void) {
    int bitis[N], kalan[N], kuyruk[200], bas = 0, son = 0;
    int eklendi[N] = {0}, gs = 0, t = 0, biten = 0, i;
    Dilim gantt[MAXG];
    for (i = 0; i < N; i++) kalan[i] = surecler[i].sure;

    while (biten < N) {
        for (i = 0; i < N; i++)                      /* gelenleri kuyruga ekle */
            if (!eklendi[i] && surecler[i].varis <= t) { kuyruk[son++] = i; eklendi[i] = 1; }
        if (bas == son) { t++; continue; }           /* kuyruk bos: bekle */
        int p = kuyruk[bas++];
        int calis = kalan[p] < QUANTUM ? kalan[p] : QUANTUM;
        gantt[gs].idx = p; gantt[gs].bas = t;
        t += calis; kalan[p] -= calis;
        gantt[gs].bit = t; gs++;
        for (i = 0; i < N; i++)                      /* bu sirada gelenleri ekle */
            if (!eklendi[i] && surecler[i].varis <= t) { kuyruk[son++] = i; eklendi[i] = 1; }
        if (kalan[p] > 0) kuyruk[son++] = p;         /* bitmediyse sona ekle */
        else { bitis[p] = t; biten++; }
    }
    char isim[40];
    sprintf(isim, "Round Robin (q=%d)", QUANTUM);
    return rapor(isim, bitis, gantt, gs);
}

int main(void) {
    int i;
    printf("Surecler (ad, varis, sure):");
    for (i = 0; i < N; i++)
        printf(" (%s, %d, %d)", surecler[i].ad, surecler[i].varis, surecler[i].sure);
    printf("\nRound Robin quantum: %d\n", QUANTUM);

    double a = fcfs(), b = sjf(), c = round_robin();
    const char *en = "FCFS";
    double min = a;
    if (b < min) { min = b; en = "SJF"; }
    if (c < min) { min = c; en = "Round Robin"; }
    printf("\nEn dusuk ortalama bekleme suresi: %s\n", en);
    return 0;
}
