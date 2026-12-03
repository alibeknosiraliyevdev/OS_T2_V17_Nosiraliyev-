# OS_T2_V17_Nosiraliyev — 2-topshiriq, 17-variant

Ko'phadlar dinamik koeffitsiyentlar massivida saqlanadi; qo'shish va ko'paytirish funksiyalari.

## Kompilyatsiya va ishga tushirish

```bash
gcc -Wall -Wextra -o main main.c
./main
```

## Xotira tekshiruvi

```bash
valgrind --leak-check=full ./main
```

Natija `valgrind.txt` faylida: `All heap blocks were freed -- no leaks are possible`.

## Misol

```
P darajasi: 2, koeffitsiyentlar (x^2, x^1, x^0): 2 -3 1
Q darajasi: 1, koeffitsiyentlar (x^1, x^0): 1 -1

P(x) = 2x^2 - 3x + 1
Q(x) = x - 1
P(x) + Q(x) = 2x^2 - 2x
P(x) * Q(x) = 2x^3 - 5x^2 + 4x - 1
```
