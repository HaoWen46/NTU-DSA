#include <stdio.h>
#include <unistd.h>
#pragma GCC optimize ("Ofast")
#define MOD 1000000007
/******************************************************************************************/
#define _isdigit(_c) ((_c) & 0x10)
#define _div10(_d) ((__int128_t)28147497671066 * (_d)) >> 48
#define MAX_SIZE 16384
static char read_buf[MAX_SIZE], write_buf[MAX_SIZE], _buf[16];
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
    register char _ch = 0;\
    register int _var = 0;\
    while (read_char(_ch)) _var = (_var << 1) + (_var << 3) + (_ch - '0');\
    _v = _var;\
} while (0)
#define output(_var) {\
    long long _x = _var, _q = _x, _len = 0;\
    for (; _q = _div10(_q); _x = _q) _buf[_len++] = (_x + '0') - ((_q << 3) + (_q << 1));\
    write_char(_x + '0');\
    while (_len--) write_char(_buf[_len]);\
    write_char('\n');\
}
/******************************************************************************************/
#define isblack(_node) (!(_node) || (_node)->color == BLACK)
#define swap(_a, _b, type) {type _c = _a; _a = _b, _b = _c;}
typedef unsigned long long uint64_t;
typedef struct node {
    enum {RED, BLACK} color: 1;
    char odd;
    int id, key;
    long long sum0, sum1;
    struct node *left, *right, *parent;
} Node;

int pool_id = 0;
Node pool[100000], *table[100000], *dead, *root = NULL;

#define new_node(_key) ({\
    Node *node;\
    if (dead) {\
        node = dead, dead = NULL;\
        node->left = node->right = node->parent = NULL;\
        node->key = _key, node->color = RED;\
        node->sum0 = _key, node->sum1 = 0;\
        node->odd = 1;\
    }\
    else {\
        node = pool + pool_id++;\
        node->key = node->sum0 = _key;\
        node->odd = 1;\
    }\
    node;\
})

#define update(X) do {\
    Node *l = X->left, *r = X->right;\
    int b = (l && l->odd);\
    X->odd = (b) ^ (r && r->odd) ^ 1;\
    X->sum0 = (l? (l->sum0): 0) + (X->key & (b - 1));\
    X->sum1 = (l? (l->sum1): 0) + (X->key & (0 - b));\
    if (r == NULL) break;\
    X->sum0 += (b)? r->sum0: r->sum1;\
    X->sum1 += (b)? r->sum1: r->sum0;\
} while (0)

#define left_rotate(_y) do {\
    Node *y = _y, *x = y->right, *p = y->parent;\
    y->right = x->left;\
    if (x->left) x->left->parent = y;\
    x->parent = p, y->parent = x, x->left = y;\
    if (p == NULL) root = x;\
    else if (y == p->left) p->left = x;\
    else p->right = x;\
    update(y); update(x);\
} while (0)

#define right_rotate(_y) do {\
    Node *y = _y, *x = y->left, *p = y->parent;\
    y->left = x->right;\
    if (x->right) x->right->parent = y;\
    x->parent = p, y->parent = x, x->right = y;\
    if (p == NULL) root = x;\
    else if (y == p->left) p->left = x;\
    else p->right = x;\
    update(y); update(x);\
} while (0)

#define insert(_key) do {\
    Node *par, *cur = root;\
    while (cur) par = cur, cur = (_key > cur->key)? cur->left: cur->right;\
    cur = (_key > par->key)? (par->left = new_node(_key)): (par->right = new_node(_key));\
    for (cur->parent = par; par && par->parent && par->color == RED;) {\
        if (par == par->parent->left) {\
            Node *uncle = par->parent->right;\
            if (uncle && uncle->color == RED) {\
                par->color = BLACK;\
                uncle->color = BLACK;\
                par->parent->color = RED;\
                update(par); update(par->parent);\
                cur = par->parent, par = cur->parent;\
            }\
            else {\
                if (cur == par->right) {\
                    cur = par; update(cur);\
                    left_rotate(cur);\
                    par = cur->parent;\
                }\
                par->color = BLACK;\
                par->parent->color = RED;\
                right_rotate(par->parent);\
            }\
        }\
        else {\
            Node *uncle = par->parent->left;\
            if (uncle && uncle->color == RED) {\
                par->color = BLACK;\
                uncle->color = BLACK;\
                par->parent->color = RED;\
                update(par); update(par->parent);\
                cur = par->parent, par = cur->parent;\
            }\
            else {\
                if (cur == par->left) {\
                    cur = par; update(cur);\
                    right_rotate(cur);\
                    par = cur->parent;\
                }\
                par->color = BLACK;\
                par->parent->color = RED;\
                left_rotate(par->parent);\
            }\
        }\
    }\
    root->color = BLACK;\
    for (; par; par = par->parent) update(par);\
} while (0)

#define delete(_index) do {\
    Node *cur = table[_index], *par, *sibling, *tmp;\
    if (cur->left && cur->right) {\
        for (tmp = cur->right; tmp->left;) tmp = tmp->left;\
        swap(table[_index], table[tmp->id], Node*);\
        swap(cur->id, tmp->id, int);\
        cur->key = tmp->key, cur = tmp;\
    }\
    dead = cur, tmp = (Node*)((uint64_t)cur->left | (uint64_t)cur->right);\
    if ((par = cur->parent) == NULL) root = tmp;\
    else if (cur == par->left) par->left = tmp;\
    else par->right = tmp;\
    if (tmp) tmp->parent = par;\
    cur = (dead->color == RED)? root: tmp;\
    while (cur != root && isblack(cur)) {\
        if (cur == par->left) {\
            sibling = par->right;\
            if (sibling->color == RED) {\
                sibling->color = BLACK;\
                par->color = RED;\
                left_rotate(par);\
                sibling = par->right;\
            }\
            if (isblack(sibling->left) && isblack(sibling->right)) {\
                sibling->color = RED; update(par);\
                cur = par, par = cur->parent;\
            }\
            else {\
                if (isblack(sibling->right)) {\
                    sibling->left->color = BLACK;\
                    sibling->color = RED;\
                    right_rotate(sibling);\
                    sibling = par->right;\
                }\
                sibling->color = par->color, par->color = BLACK;\
                sibling->right->color = BLACK;\
                left_rotate(par);\
                cur = root;\
            }\
        }\
        else {\
            sibling = par->left;\
            if (sibling->color == RED) {\
                sibling->color = BLACK;\
                par->color = RED;\
                right_rotate(par);\
                sibling = par->left;\
            }\
            if (isblack(sibling->left) && isblack(sibling->right)) {\
                sibling->color = RED; update(par);\
                cur = par, par = cur->parent;\
            }\
            else {\
                if (isblack(sibling->left)) {\
                    sibling->right->color = BLACK;\
                    sibling->color = RED;\
                    left_rotate(sibling);\
                    sibling = par->left;\
                }\
                sibling->color = par->color, par->color = BLACK;\
                sibling->left->color = BLACK;\
                right_rotate(par);\
                cur = root;\
            }\
        }\
    }\
    cur->color = BLACK;\
    for (; par; par = par->parent) update(par);\
} while (0)

int base[100000], diff[100000];

int main() {
    unsigned long long x, sum = 0;
    int i, a, b, c, d, e, f, n, m; input(n); input(m); input(a); input(b);
    *diff = (a > b)? (*base = a) - b: (*base = b) - a, *table = pool;
    root = new_node(*diff), root->color = BLACK, sum += *base;
    for (i = 1; i < n; i++) {
        table[i] = pool + i, table[i]->id = i; input(a); input(b);
        diff[i] = (a > b)? (base[i] = a) - b: (base[i] = b) - a;
        insert(diff[i]); sum += base[i];
    }
    x = sum - root->sum0; output(x); x %= MOD;
    while (--m) {
        input(i);input(c);input(d);input(e);input(f);
        sum -= base[i -= 1], a = (x * c + d) % MOD, b = (x * e + f) % MOD;
        diff[i] = (a > b)? (base[i] = a) - b: (base[i] = b) - a; 
        delete(i); insert(diff[i]); x = (sum += base[i]) - root->sum0; 
        output(x); x %= MOD;
    }
    write(1, write_buf, write_ptr);
    return 0;
}