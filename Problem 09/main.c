#include <stdio.h>
#include <string.h>
#include <unistd.h>
#pragma GCC optimize ("Ofast")
/******************************************************************************************/
#define _isdigit(_c) ((_c) & 0x10)
#define _div10(_d) ((_d) = 429496730LLU*(_d) >> 32)
#define MAX_SIZE 8192
static char read_buf[MAX_SIZE], write_buf[MAX_SIZE], _buf[8];
static int read_ptr = MAX_SIZE, write_ptr = 0;
#define read_char(_w) ({\
    if (read_ptr == MAX_SIZE) read(0, read_buf, MAX_SIZE), read_ptr = 0;\
    _w = read_buf[read_ptr++];\
    _w & 0x10;\
})
#define write_char(_w) {\
    write_buf[write_ptr++] = _w;\
    if (write_ptr == MAX_SIZE) write(1, write_buf, MAX_SIZE), write_ptr = 0;\
}
#define input(_v) do {\
    char _ch = 0;\
    register int _var = 0;\
    while (read_char(_ch)) _var = (_var << 1) + (_var << 3) + (_ch - '0');\
    _v = _var;\
} while (0)
#define output(_var) {\
    int _x = _var, _q = _x, _len = 0;\
    for (; _div10(_q); _x = _q) _buf[_len++] = (_x + '0') - ((_q << 3) + (_q << 1));\
    write_char((_x + '0') - ((_q << 3) + (_q << 1)));\
    while (_len--) write_char(_buf[_len]);\
    write_char(' ');\
}
/******************************************************************************************/
#define ARR_SIZE 200000

struct rec {
    int i, h;
} heap_buf[ARR_SIZE * 32], *heap_ptr = heap_buf, *p, *z;

struct Set {
    int base, size, cap, atk, jmp;
    struct rec *heap;
} dsu[ARR_SIZE];

int n, m, ans[ARR_SIZE], root[ARR_SIZE], a[ARR_SIZE], rank[ARR_SIZE], stk[ARR_SIZE];
unsigned char dead[ARR_SIZE];

#define find(B) ({\
    int A = B, k = 0, rt;\
    for (; root[A] != A; A = root[A]) stk[k++] = A;\
    for (rt = root[A]; k;) root[stk[--k]] = rt;\
    rt;\
})

#define pop(x) do {\
    int i, l, r, k, n = dsu[x].size--;\
    struct rec *hp = dsu[x].heap;\
    ans[hp->i] += dsu[x].jmp;\
    dsu[x].atk -= a[hp->i];\
    dead[hp->i] = 1, hp--;\
    for (hp[i = 1] = hp[k = n]; ; i = k) {\
        r = (l = i << 1) + 1, k = n;\
        if (l < n && hp[l].h < hp[k].h) k = l;\
        if (r < n && hp[r].h < hp[k].h) k = r;\
        if (k == n) break;\
        hp[i] = hp[k];\
    }\
    hp[i] = hp[n];\
} while (0)

#define merge(x, y) do {\
    int i, j, r, n = dsu[x].size + dsu[y].size;\
    struct rec *hp1 = dsu[x].heap, *hp2 = dsu[y].heap, tmp;\
    if (n > dsu[x].cap) {\
        dsu[x].heap = heap_ptr;\
        heap_ptr += (dsu[x].cap <<= 1);\
        memcpy(dsu[x].heap, hp1, dsu[x].size << 3);\
        hp1 = dsu[x].heap;\
    }\
    for (i = dsu[x].size, hp1--; ++i <= n;) {\
        tmp = hp1[j = i] = *(hp2++), r = j >> 1;\
        for (; j > 1 && tmp.h < hp1[r].h; j = r, r >>= 1) hp1[j] = hp1[r];\
        hp1[j] = tmp;\
    }\
    dsu[x].atk += dsu[y].atk, dsu[x].size = n;\
    if (rank[x] < rank[y]) root[x] = y, dsu[y] = dsu[x];\
    else root[y] = x, rank[x] += rank[x] == rank[y];\
} while (0)

int main() {
    int i, j, k, t, x, y; input(n); input(m);
    for (i = 0; i < n; i++) {
        dsu[i].cap = 8;
        dsu[i].size = 1;
        dsu[i].heap = heap_ptr;
        dsu[i].heap->i = i;
        input(dsu[i].heap->h);
        heap_ptr += 8;
    }
    for (i = 0; i < n; i++) {
        input(a[i]);
        root[i] = i;
        dsu[i].atk = a[i];
    }
    while (m--) {
        input(x); input(y); x -= 1, y -= 1;
        if (dead[x] || dead[y]) continue;
        x = find(x), y = find(y);
        if (x == y) continue;
        k = dsu[x].atk + dsu[y].base;
        while (dsu[y].size && dsu[y].heap->h <= k) pop(y);
        if (dsu[x].size >= dsu[y].size) {
            dsu[x].jmp++, z = (p = dsu[y].heap) + dsu[y].size;
            if (dsu[y].size == 0) continue;
            k -= dsu[x].base, t = dsu[y].jmp - dsu[x].jmp;
            for (; p < z; p++) p->h -= k, ans[p->i] += t;
            merge(x, y);
        }
        else {
            dsu[y].base += dsu[x].atk, z = (p = dsu[x].heap) + dsu[x].size;
            k = dsu[y].base - dsu[x].base, t = dsu[x].jmp - dsu[y].jmp + 1;
            for (; p < z; p++) p->h += k, ans[p->i] += t;
            merge(y, x);
        }
    }
    ans[0] = 20;
    for (i = 0; i < n; i++) output(ans[i] + ((dead[i])? 0: dsu[find(i)].jmp));
    write(1, write_buf, write_ptr);
    return 0;
}
