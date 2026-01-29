#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#pragma GCC optimize ("Ofast")

#define MAX_SIZE 8192
static char read_buf[MAX_SIZE], write_buf[MAX_SIZE];
static int read_ptr = MAX_SIZE, write_ptr = 0;
#define read_char(_w) ({\
    if (read_ptr == MAX_SIZE) read(0, read_buf, MAX_SIZE), read_ptr = 0;\
    _w = read_buf[read_ptr++];\
    _w & 0x10;\
})
#define write_char(_w) do {\
    write_buf[write_ptr++] = _w;\
    if (write_ptr == MAX_SIZE) write(1, write_buf, MAX_SIZE), write_ptr = 0;\
} while (0)
#define input(_var) do {\
    _var = 0;\
    static char _ch = 0;\
    while (!_isdigit(_ch)) read_char(_ch);\
    while (_isdigit(_ch)) {\
        _var = (_var << 1) + (_var << 3) + _ch - '0';\
        read_char(_ch);\
    }\
} while (0)
#define output(_var) do {\
    static char _buf[16];\
    int _x = _var, _q = _x, _len = 0;\
    for (; _q = _div10(_q); _x = _q) _buf[_len++] = _x - ((_q << 3) + (_q << 1));\
    write_char(_x - ((_q << 3) + (_q << 1)) + '0');\
    while (_len--) write_char(_buf[_len] + '0');\
} while (0)

struct big_int {
    int8_t num[512];
    uint16_t len;
} d1, d2;

static inline int compare(const struct big_int *a, const struct big_int *b) {
    if (a->len > b->len) return 1;
    if (a->len < b->len) return 0;
    int i = a->len - 1;
    while (i >= 0 && a->num[i] == b->num[i]) i--;
    return i >= 0 && a->num[i] > b->num[i];
}

#define subtract(x, y) do {\
    for (j = 0; j < y->len; j++) {\
        x->num[j] -= y->num[j];\
        if (x->num[j] >= 0) continue;\
        x->num[j] += 10, x->num[j + 1]--;\
    }\
    while (j < x->len && x->num[j] < 0) x->num[j] += 10, x->num[++j]--;\
    while (x->len > 0 && x->num[x->len - 1] == 0) x->len--;\
} while (0)

#define divide_by_2(x) do {\
    for (j = x->len; j--; j) {\
        if (x->num[j] & 1) x->num[j - 1] += 10;\
        x->num[j] >>= 1;\
    }\
    if (x->num[x->len - 1] == 0) x->len--;\
} while (0)

#define multiply_by_2(x) do {\
    register int carry = 0;\
    for (j = 0; j < x->len; j++) {\
        x->num[j] = x->num[j] << 1 | carry, carry = 0;\
        if (x->num[j] > 9) x->num[j] -= 10, carry = 1;\
    }\
    if (carry) x->num[x->len++] = 1;\
} while (0)

#define swap(x, y) do {\
    void *t = x;\
    x = y, y = t;\
} while (0)

int main() {
    int i, j, k = 0, n1 = 0, n2 = 0;
    struct big_int *a = &d1, *b = &d2;
    char i1[512], i2[512];
    while (read_char(i1[n1])) n1++;
    while (read_char(i2[n2])) n2++;
    a->len = n1, b->len = n2;
    for (i = 0; i < a->len; i++) a->num[a->len - i - 1] = i1[i] - '0';
    for (i = 0; i < b->len; i++) b->num[b->len - i - 1] = i2[i] - '0';
    while (a->len && b->len) {
        if ((~a->num[0] & 1) && (~b->num[0] & 1)) {
            divide_by_2(a);
            divide_by_2(b);
            k++;
        }
        else if (~a->num[0] & 1) divide_by_2(a);
        else if (~b->num[0] & 1) divide_by_2(b);
        if (compare(a, b)) subtract(a, b);
        else subtract(b, a);
    }
    if (!compare(a, b)) swap(a, b);
    while (k--) multiply_by_2(a);
    for (i = a->len; i--;) write_char(a->num[i] + '0');
    write(1, write_buf, write_ptr);
    return 0;
}