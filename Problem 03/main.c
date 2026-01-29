#include <stdio.h>
#include <unistd.h>
#pragma GCC optimize ("Ofast")
#define isdigit(c) ((c) & 0x10)
#define div10(d) (429496730LLU*(d) >> 32)
#define MAX_SIZE 8192
static char read_buf[MAX_SIZE], write_buf[MAX_SIZE], _buf[16];
static int read_ptr = MAX_SIZE, write_ptr = 0;
#define read_char(w) do {\
    if (read_ptr == MAX_SIZE) read(0, read_buf, MAX_SIZE), read_ptr = 0;\
    w = read_buf[read_ptr++];\
} while (0)
#define write_char(w) do {\
    write_buf[write_ptr++] = w;\
    if (write_ptr == MAX_SIZE) write(1, write_buf, MAX_SIZE), write_ptr = 0;\
} while (0)
#define input(y) do {\
    char ch;\
    register int x = 0;\
    read_char(ch);\
    while (isdigit(ch)) {\
        x = (x << 1) + (x << 3) + (ch - '0');\
        read_char(ch);\
    }\
    y = x;\
} while (0)

#define output(var) do {\
    int x = var, q = x, len = 0;\
    for (; q = div10(q); x = q) _buf[len++] = x - ((q << 3) + (q << 1));\
    write_char(' ');\
    write_char((x + '0') - ((q << 3) + (q << 1)));\
    while (len--) write_char(_buf[len] + '0');\
} while (0)

#define print(_str) do {\
    char *p = _str;\
    while (*p) write_char(*(p++));\
} while (0)


int main() {
    int i, k = 1, f = 0, n, m, stk[1024][2];
    input(n); input(m); input(stk[0][1]);
    stk[0][0] = 1; print("Round 1:");
    for (i = 2; i <= n; i++) {
        int val; input(val);
        write_char('\n');
        write_char('R');
        write_char('o');
        write_char('u');
        write_char('n');
        write_char('d');
        output(i);
        write_char(':');
        while (k != f && stk[(k - 1) & 1023][1] < val) {
            k = (k - 1) & 1023;
            output(stk[k][0]);
        }
        if (((k - f) & 1023) == m) {
            output(stk[f][0]);
            f = (f + 1) & 1023;
        }
        stk[k][0] = i, stk[k][1] = val;
        k = (k + 1) & 1023;
    }
    print("\nFinal:");
    while (k != f) {
        k = (k - 1) & 1023;
        output(stk[k][0]);
    }
    write(1, write_buf, write_ptr);
    return 0;
}