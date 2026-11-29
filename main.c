#include <stdio.h>
#include <string.h>

char mem1[65536];          // 64 КБ
char mem2[256 * 1024];     // 256 КБ
const char *CPUTRUE = "i5-11400";

void print_num(long long n) {
    char b[20]; int i = 0;
    if (n == 0){
         putchar('0');
        return;
    }
    while (n > 0){
        b[i++] = (n % 10) + '0';
        n /= 10;
    }
    while (i > 0) putchar(b[--i]);
}

int main() {
    setbuf(stdin, NULL);
    char model[64];
    int mlen = 0, c;

    // Чтение модели процесора
    while ((c = getchar()) != EOF && c != '\n' && c != ' ' && mlen < 63)
        model[mlen++] = (char)c;
    model[mlen] = '\0';

    // Чтение N
    long long N = 0;
    while (c != EOF && (c < '0' || c > '9')) c = getchar();//с 48-57
    while (c >= '0' && c <= '9'){
        N = N * 10 + (c - '0');
        c = getchar();
    }
    if (N > 100000) N = 100000;// если число больше нужного

    // Нагрузка
    long long sum = 0;
    for (long long i = 1; i <= N; i++) {
        sum += i;
        mem1[i % 65536] = (char)(i % 256);//тк char 256
        mem2[i % (256 * 1024)] = (char)((sum + i) % 256);
    }

    // Вывод
    putchar('\n');
    print_num(sum);
    putchar('\n');

    // Шифр
    char s[20]; int len = 0; long long t = sum;
    if (t == 0) s[len++] = '0';
    else {
        char r[20]; int rl = 0;
        while (t > 0) {
            r[rl++] = (t % 10) + '0';
            t /= 10;
        }
        while (rl > 0) s[len++] = r[--rl];
    }
//другая модель процесора
    for (int i = 0; i < len; i++){
        int d = s[i] - '0';
        int k = (unsigned char)model[i % mlen];
        putchar('0' + (d + k) % 10);
    }
    putchar('\n');

    if (strcmp(model, CPUTRUE) != 0){
        putchar('H');

    int homel = 8;
    for (int i = 0; i < len; i++){
        int d = s[i] - '0';
        int k = (unsigned char)CPUTRUE[i % homel];
        putchar('0' + (d + k) % 10);
    }

    putchar('\n');
}
    return 0;
}