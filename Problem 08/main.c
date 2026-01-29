#include <stdio.h>
#include <unistd.h>
#pragma GCC optimize ("Ofast")
#define ARR_SIZE 2097152
/******************************************************************************************/
#define _isdigit(_c) ((_c) & 0x10)
#define _div10(_d) (429496730LLU*(_d) >> 32)
#define MAX_SIZE 8192
static char read_buf[ARR_SIZE], write_buf[MAX_SIZE];
static int read_ptr = 0, write_ptr = 0;
#define read_char(_w) do {\
    _w = read_buf[read_ptr++];\
} while (0)
#define write_char(_w) do {\
    write_buf[write_ptr++] = _w;\
} while (0)
#define input(_var) do {\
    char _ch = 0;\
    while (!_isdigit(_ch)) read_char(_ch);\
    while (_isdigit(_ch)) {\
        _var = (_var << 1) + (_var << 3) + (_ch - '0');\
        read_char(_ch);\
    }\
} while (0)
#define output(_var) do {\
    static char _buf[16];\
    int _x = _var, _q = _x, _len = 0;\
    for (; _q = _div10(_q); _x = _q) _buf[_len++] = _x - ((_q << 3) + (_q << 1));\
    write_char((_x + '0') - ((_q << 3) + (_q << 1)));\
    while (_len--) write_char(_buf[_len] + '0');\
} while (0)
/******************************************************************************************/
int n, m, lps[ARR_SIZE >> 1], lsp[ARR_SIZE], *lst;
char *s, *p, *r, *g, *ptr;

int main() {
    read(0, read_buf, ARR_SIZE);
    int i, j, k, u, ans = 0, *x, *y; input(n); input(m);
    u = m + n, lst = lsp + u, g = s + u - 1;
    s = read_buf + read_ptr, p = s + n + 1, r = s + u;
    for (x = lst, i = u - 1, j = 0; i >= 0; i--) {
        while (j && (s[i] != r[j])) j = lst[j + 1];
        *(--x) = (s[i] == r[j])? --j: 0;
    }
    g = p + 1;
    for (y = (x = lps) + m, j = 0; ++x < y;) {
        while (j && (*g != p[j])) j = lps[j - 1];
        *(x) = (*(g++) == p[j])? ++j: 0;
    }
    int t = m - 1, *v = lsp; g = s;
    for (i = j = 0; i < t; i++) {
        while (j && (*g != p[j])) j = lps[j - 1];
        j += (*(g++) == p[j]);
    }
    for (; i < n; i++) {
        while (j && (*g != p[j])) j = lps[j - 1];
        j += (*(g++) == p[j]), k = m + *(v++);
        ans += (k == 0) | (j == k);
    }
    output(ans);
    write(1, write_buf, write_ptr);
    return 0;
}