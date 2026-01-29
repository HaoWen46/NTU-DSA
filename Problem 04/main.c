#include <stdio.h>
#include <unistd.h>
#define isdigit(c) ((unsigned)((c)-'0') < 10)
#define div10(d) (429496730LLU*(d) >> 32)
#define MAX_SIZE 8192

char read_buf[MAX_SIZE], write_buf[MAX_SIZE];
int read_ptr = MAX_SIZE, write_ptr = 0;

#define read_char(w) do {\
    if (read_ptr == MAX_SIZE) read(0, read_buf, MAX_SIZE), read_ptr = 0;\
    w = read_buf[read_ptr++];\
} while (0)

#define write_char(w) do {\
    write_buf[write_ptr++] = w;\
    if (write_ptr == MAX_SIZE) write(1, write_buf, MAX_SIZE), write_ptr = 0;\
} while (0)

#define input(var) do {\
    var = 0;\
    static char ch = 0;\
    while (!isdigit(ch)) read_char(ch);\
    while (isdigit(ch)) {\
        var = (var << 1) + (var << 3) + ch - '0';\
        read_char(ch);\
    }\
} while (0)

#define output(var) do {\
    static char buf[16];\
    int x = var, q = x, len = 0;\
    for (; q = div10(q); x = q) buf[len++] = x - ((q << 3) + (q << 1));\
    write_char(x - ((q << 3) + (q << 1)) + '0');\
    while (len--) write_char(buf[len] + '0');\
} while (0)

#define print(str) do {\
    char *p = str;\
    while (*p) write_char(*(p++));\
} while (0)

int main() {
    int i, k = 1, t = 1, f = 0, n, m, stk[4096][4], r = 0, x = 0, pts;
    input(n); input(m); input(stk[0][1]); print("Round 1:");
    stk[0][0] = 1, stk[0][2] = 0;
    for (i = 2; i <= n; i++) {
        int val; input(val);
        write_char('\n');
        write_char('R');
        write_char('o');
        write_char('u');
        write_char('n');
        write_char('d');
        write_char(' ');
        output(i); write_char(':');
        while (k != f && stk[(k - 1) & 4095][1] < val) {
            k = (k - 1) & 4095;
            pts = (i - stk[k][0]) * (m - stk[k][2]) + x - stk[k][3];
            write_char(' '); output(stk[k][0]);
            write_char(','); output(pts);
            t--;
        }
        if (((k - f) & 4095) == m) {
            pts = (i - stk[f][0]) * (m - stk[f][2]) + x - stk[f][3];
            write_char(' '); output(stk[f][0]);
            write_char(','); output(pts);
            f = (f + 1) & 4095;
            r++;
        }
        stk[k][0] = i, stk[k][1] = val;
        stk[k][2] = t++, stk[k][3] = x;
        x += r;
        k = (k + 1) & 4095;
    }
    print("\nFinal:"); n++;
    while (k != f) {
        k = (k - 1) & 4095;
        pts = (n - stk[k][0]) * (m - stk[k][2]) + x - stk[k][3];
        write_char(' '); output(stk[k][0]);
        write_char(','); output(pts);
    }
    write(1, write_buf, write_ptr);
    return 0;
}