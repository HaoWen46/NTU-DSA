#include <stdio.h>
#include <unistd.h>
#pragma GCC optimize ("Ofast")
/******************************************************************************************/
#define _isdigit(_c) ((_c) & 0x10)
#define _div10(_d) ((__int128_t)28147497671066 * (_d)) >> 48
#define MAX_SIZE 16384
static char read_buf[MAX_SIZE], write_buf[MAX_SIZE], _buf[32];
static int read_ptr = MAX_SIZE, write_ptr = 0;
#define read_char(_w) ({\
    if (read_ptr == MAX_SIZE) read(0, read_buf, MAX_SIZE), read_ptr = 0;\
    _w = read_buf[read_ptr++];\
    _w & 0x40;\
})
#define write_char(_w) do {\
    write_buf[write_ptr++] = _w;\
    if (write_ptr == MAX_SIZE) write(1, write_buf, MAX_SIZE), write_ptr = 0;\
} while (0)
#define input(_v) do {\
    register char _ch = 0;\
    register int _var = 0;\
    read_char(_ch);\
    while (_isdigit(_ch)) {\
        _var = (_var << 1) + (_var << 3) + (_ch - '0');\
        read_char(_ch);\
    }\
    _v = _var;\
} while (0)
#define read_str(buffer) ({\
    char *ptr = buffer;\
    while (read_char(*ptr)) {*ptr -= 'a'; ptr++;}\
    ptr;\
})
#define output(_var) {\
    long long _x = _var, _q = _x, _len = 0;\
    for (; _q = _div10(_q); _x = _q) _buf[_len++] = _x - (_q << 3) - (_q << 1);\
    write_char(_x + '0');\
    while (_len--) write_char(_buf[_len] + '0');\
    write_char('\n');\
}
/******************************************************************************************/
#define MOD1 1249999
#define MOD2 29996224275833
#define min(a, b) (((a) < (b))? (a): (b))

int m, p_id, d_id;
unsigned long long ans, d = 1;

typedef struct node {
    int cnt;
    long long key;
    struct node *next;
} Node;

Node head[1250000], pool[250000], *dead[250000];

#define new_node(_key) ({\
    Node *node = (d_id)? dead[--d_id]: &pool[p_id++];\
    node->cnt = 1, node->key = _key, node->next = NULL;\
    node;\
})

#define insert(h) do {\
    Node *prv = head + (h % MOD1), *cur = prv->next;\
    while (cur && cur->key != h) prv = cur, cur = cur->next;\
    if (cur == NULL) prv->next = new_node(h);\
    else ans += cur->cnt++;\
} while (0)

#define delete(h) do {\
    Node *prv = head + (h % MOD1), *cur = prv->next;\
    while (cur->key != h) prv = cur, cur = cur->next;\
    if (--cur->cnt) ans -= cur->cnt;\
    else dead[d_id++] = cur, prv->next = cur->next;\
} while (0)

#define compute(str) do {\
    long long res = 1e15, t = *str;\
    for (int j = 1; j < m; j++) t = (t << 5) + str[j], t = (t >= MOD2)? t % MOD2: t;\
    for (int j = 0; j < m; j++) t = ((t << 5) + d * str[j]) % MOD2, t = (t >= MOD2)? t % MOD2: t, res = min(res, t);\
    h = res;\
} while (0)

int main() {
    int i, n, q;
    long long h; 
    char k, str[1000000];
    input(n); input(q); m = read_str(str) - str;
    for (i = m; i > 0; i--) d = (d << 5) % MOD2;
    d = (d)? MOD2 - d + 1: 1; compute(str); insert(h);
    for (i = n; i > 1; i--) {
        read_str(str);
        compute(str);
        insert(h);
    }
    output(ans);
    while (q--) {
        read_char(k);
        if (read_ptr == MAX_SIZE) {
            read(0, read_buf, read_ptr);
            read_ptr = 0;
        }
        read_ptr++;
        read_str(str); compute(str);
        if (k == '1') insert(h);
        else delete(h);
        output(ans);
    }
    write(1, write_buf, write_ptr);
    return 0;
}