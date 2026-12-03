/*
 * 2-topshiriq, 17-variant
 * Ko'phadlarni dinamik koeffitsiyentlar massivida saqlash;
 * ularni qo'shish va ko'paytirish funksiyalari.
 *
 * Ko'phad: P(x) = k[0] + k[1]*x + k[2]*x^2 + ... + k[daraja]*x^daraja
 * Koeffitsiyentlar massivi uzunligi daraja + 1, xotira malloc bilan olinadi.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o main main.c
 * Tekshirish:    valgrind --leak-check=full ./main
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QATOR_UZ 256
#define MAX_DARAJA 1000          /* ma'nosiz katta darajani rad etish uchun */

typedef struct {
    int daraja;                  /* eng katta daraja */
    double *k;                   /* daraja + 1 ta koeffitsiyent (dinamik) */
} Kophad;

/* ------------------- kiritish yordamchilari ------------------- */

int qator_oqi(char *buf, int hajm)
{
    if (fgets(buf, hajm, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Natija pointer orqali qaytadi; satr to'liq butun son bo'lsa 1. */
int butun_oqi(const char *satr, int *natija)
{
    char *oxiri;
    long v = strtol(satr, &oxiri, 10);
    if (oxiri == satr)
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0')
        return 0;
    *natija = (int)v;
    return 1;
}

int haqiqiy_oqi(const char *satr, double *natija)
{
    char *oxiri;
    double v = strtod(satr, &oxiri);
    if (oxiri == satr)
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0')
        return 0;
    *natija = v;
    return 1;
}

/* ------------------- ko'phad funksiyalari ------------------- */

/* Berilgan darajali, nollar bilan to'ldirilgan ko'phad yaratadi.
 * Xotira yetmasa NULL qaytaradi. */
Kophad *kophad_yarat(int daraja)
{
    Kophad *p = malloc(sizeof(Kophad));
    if (p == NULL)
        return NULL;
    p->daraja = daraja;
    p->k = calloc((size_t)daraja + 1, sizeof(double));
    if (p->k == NULL) {          /* ikkinchi ajratish muvaffaqiyatsiz */
        free(p);                 /* birinchisini qaytarib beramiz */
        return NULL;
    }
    return p;
}

/* Ko'phadni to'liq bo'shatadi va chaqiruvchidagi pointerni NULL qiladi
 * (argument pointer orqali o'zgartiriladi). */
void kophad_ozod(Kophad **pp)
{
    if (pp == NULL || *pp == NULL)
        return;
    free((*pp)->k);
    free(*pp);
    *pp = NULL;
}

/* Bosh koeffitsiyent(lar) 0 bo'lsa darajani kamaytiradi va massivni
 * realloc bilan qisqartiradi. Ko'phad pointer orqali o'zgartiriladi.
 * Xato bo'lsa 0, aks holda 1 qaytaradi. */
int kophad_normallashtir(Kophad *p)
{
    int yangi = p->daraja;
    double *t;
    while (yangi > 0 && p->k[yangi] == 0.0)
        yangi--;
    if (yangi == p->daraja)
        return 1;
    t = realloc(p->k, ((size_t)yangi + 1) * sizeof(double));
    if (t == NULL)               /* eski blok hali ham p->k da, yo'qolmaydi */
        return 0;
    p->k = t;
    p->daraja = yangi;
    return 1;
}

/* Ikki ko'phad yig'indisi -- yangi dinamik ko'phad. */
Kophad *kophad_qosh(const Kophad *a, const Kophad *b)
{
    int d = a->daraja > b->daraja ? a->daraja : b->daraja;
    int i;
    Kophad *r = kophad_yarat(d);
    if (r == NULL)
        return NULL;
    for (i = 0; i <= a->daraja; i++)
        r->k[i] += a->k[i];
    for (i = 0; i <= b->daraja; i++)
        r->k[i] += b->k[i];
    if (!kophad_normallashtir(r)) {      /* masalan (x^2+1) + (-x^2) = 1 */
        kophad_ozod(&r);
        return NULL;
    }
    return r;
}

/* Ikki ko'phad ko'paytmasi: (a*b)[i+j] += a[i] * b[j]. */
Kophad *kophad_kopaytir(const Kophad *a, const Kophad *b)
{
    int i, j;
    Kophad *r = kophad_yarat(a->daraja + b->daraja);
    if (r == NULL)
        return NULL;
    for (i = 0; i <= a->daraja; i++)
        for (j = 0; j <= b->daraja; j++)
            r->k[i + j] += a->k[i] * b->k[j];
    if (!kophad_normallashtir(r)) {      /* biror ko'paytuvchi 0 bo'lsa */
        kophad_ozod(&r);
        return NULL;
    }
    return r;
}

/* Ko'phadni odatiy ko'rinishda chiqaradi: 2x^2 - 3x + 1 */
void kophad_chiqar(const char *nom, const Kophad *p)
{
    int i, birinchi = 1;
    printf("%s = ", nom);
    for (i = p->daraja; i >= 0; i--) {
        double c = p->k[i];
        double m = c < 0 ? -c : c;
        if (c == 0.0)
            continue;
        if (birinchi) {
            if (c < 0)
                printf("-");
        } else {
            printf("%s", c < 0 ? " - " : " + ");
        }
        if (m != 1.0 || i == 0)
            printf("%g", m);
        if (i >= 1)
            printf("x");
        if (i >= 2)
            printf("^%d", i);
        birinchi = 0;
    }
    if (birinchi)                /* barcha koeffitsiyentlar nol */
        printf("0");
    printf("\n");
}

/* Ko'phadni foydalanuvchidan o'qiydi. Xato bo'lsa NULL qaytaradi
 * (o'sha paytgacha ajratilgan xotira bo'shatiladi). */
Kophad *kophad_oqi(const char *nom)
{
    char buf[QATOR_UZ];
    int daraja, i;
    Kophad *p;

    printf("%s ko'phad darajasini kiriting (0..%d): ", nom, MAX_DARAJA);
    if (!qator_oqi(buf, QATOR_UZ))
        return NULL;
    if (!butun_oqi(buf, &daraja) || daraja < 0 || daraja > MAX_DARAJA) {
        printf("Xato: daraja 0..%d oralig'idagi butun son bo'lishi kerak!\n",
               MAX_DARAJA);
        return NULL;
    }

    p = kophad_yarat(daraja);
    if (p == NULL) {
        printf("Xato: xotira ajratib bo'lmadi!\n");
        return NULL;
    }
    printf("Adres: %s struktura = %p, koeffitsiyentlar massivi = %p\n",
           nom, (void *)p, (void *)p->k);

    for (i = daraja; i >= 0; i--) {
        printf("  x^%d oldidagi koeffitsiyent: ", i);
        if (!qator_oqi(buf, QATOR_UZ) || !haqiqiy_oqi(buf, &p->k[i])) {
            printf("Xato: son kiritilmadi!\n");
            kophad_ozod(&p);     /* qisman to'ldirilgan ko'phadni bo'shatamiz */
            return NULL;
        }
    }
    if (!kophad_normallashtir(p)) {
        kophad_ozod(&p);
        return NULL;
    }
    return p;
}

/* ------------------- asosiy dastur ------------------- */

int main(void)
{
    Kophad *a = NULL, *b = NULL, *yig = NULL, *kop = NULL;
    int kod = 0;

    a = kophad_oqi("P");
    if (a == NULL) { kod = 1; goto tozalash; }
    b = kophad_oqi("Q");
    if (b == NULL) { kod = 1; goto tozalash; }

    printf("\n");
    kophad_chiqar("P(x)", a);
    kophad_chiqar("Q(x)", b);

    yig = kophad_qosh(a, b);
    kop = kophad_kopaytir(a, b);
    if (yig == NULL || kop == NULL) {
        printf("Xato: natija uchun xotira ajratib bo'lmadi!\n");
        kod = 1;
        goto tozalash;
    }
    kophad_chiqar("P(x) + Q(x)", yig);
    kophad_chiqar("P(x) * Q(x)", kop);

tozalash:
    /* Barcha xotira bitta joyda bo'shatiladi; NULL bo'lsa hech narsa qilmaydi */
    kophad_ozod(&a);
    kophad_ozod(&b);
    kophad_ozod(&yig);
    kophad_ozod(&kop);
    printf("Barcha xotira bo'shatildi (a = %p).\n", (void *)a);
    return kod;
}
