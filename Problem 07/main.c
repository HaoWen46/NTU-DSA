#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ARR_SIZE 300000
/******************************************************************************************/
#define _isdigit(_c) ((unsigned)((_c)-'0') < 10)
#define _div10(_d) (429496730LLU*(_d) >> 32)
#define MAX_SIZE 8192
static char read_buf[MAX_SIZE], write_buf[MAX_SIZE];
static int read_ptr = MAX_SIZE, write_ptr = 0;
#define read_char(_w) do {\
    if (read_ptr == MAX_SIZE) read(0, read_buf, MAX_SIZE), read_ptr = 0;\
    _w = read_buf[read_ptr++];\
} while (0)
#define write_char(_w) do {\
    write_buf[write_ptr++] = _w;\
    if (write_ptr == MAX_SIZE) write(1, write_buf, MAX_SIZE), write_ptr = 0;\
} while (0)
#define input(_var) do {\
    _var = 0;\
    int _minus = 0;\
    static char _ch = 0;\
    while (!_isdigit(_ch) && _ch != '-') read_char(_ch);\
    if (_ch == '-') {_minus = 1; read_char(_ch);}\
    while (_isdigit(_ch)) {\
        _var = (_var << 1) + (_var << 3) + _ch - '0';\
        read_char(_ch);\
    }\
    if (_minus) _var = -_var;\
} while (0)
#define output(_var) do {\
    static char _buf[16];\
    int _x = _var, _q = _x, _len = 0;\
    for (; _q = _div10(_q); _x = _q) _buf[_len++] = _x - ((_q << 3) + (_q << 1));\
    write_char(_x - ((_q << 3) + (_q << 1)) + '0');\
    while (_len--) write_char(_buf[_len] + '0');\
} while (0)
#define print(_str) do {\
    char *_p = _str;\
    while (*_p) write_char(*(_p++));\
} while (0)
/******************************************************************************************/
#define swap(_t1, _t2) do {\
    int _t = _t1;\
    _t1 = _t2, _t2 = _t;\
} while (0)

struct listnode {
    int i, a, b;
    struct listnode *next;
} tin[ARR_SIZE], *lst[ARR_SIZE], *arr[ARR_SIZE], dummy, *head = &dummy, *tail;

struct table {
    int p, len;
    struct listnode *apt;
} table[ARR_SIZE];

int n, m, map_len = 1, map[ARR_SIZE];

static inline int get_index(int key) {
    int l = 0, r = map_len - 1, mid;
    while (l + 32 <= r) {
        mid = (l + r) >> 1;
        if (map[mid] < key) l = mid + 1;
        else if (map[mid] > key) r = mid - 1;
        else return mid;
    }
    for (; l <= r; l++) {
        if (map[l] == key) return l;
    }
    return -1;
}

static inline int query(const int index, const int limit) {
    struct listnode *v = table[index].apt;
    int p = table[index].p, l, r, mid, t = table[index].len;
    if (v[p].a > limit) return p - 1;
    if (p && v[0].a <= limit) l = 0, r = p - 1;
    else l = p, r = table[index].len - 1, t = 0;
    while (l + 32 < r) {
        mid = (l + r + 1) >> 1;
        if (v[mid].a <= limit) l = mid;
        else r = mid - 1;
    }
    while (l < r && v[l + 1].a <= limit) l++;
    return l + t;
}

static inline void radix_sort1() {
    static struct listnode res[ARR_SIZE];
    int i, j, count[1024] = {};
    for (i = 0; i < 30; i += 10) {
        for (j = 0; j < n; j++) count[(tin[j].b >> i) & 1023]++;
        for (j = 1; j < 1024; j++) count[j] += count[j - 1];
        for (j = n - 1; j >= 0; j--) res[--count[(tin[j].b >> i) & 1023]] = tin[j];
        for (j = 0; j < n; j++) tin[j] = res[j];
    }
}

static inline void radix_sort2(struct listnode *ptr, int k) {
    static struct listnode res[ARR_SIZE];
    int i, j, count[1024] = {};
    for (i = 0; i < 30; i += 10) {
        for (j = 0; j < k; j++) count[(ptr[j].a >> i) & 1023]++;
        for (j = 1; j < 1024; j++) count[j] += count[j - 1];
        for (j = k - 1; j >= 0; j--) res[--count[(ptr[j].a >> i) & 1023]] = ptr[j];
        for (j = 0; j < k; j++) ptr[j] = res[j];
    }
}

/*
void merge_sort1(int l, int r) {
    if (r - l <= 48) {
        for (int i = l + 1; i <= r; i++) {
            int j = i - 1;
            struct listnode tmp = tin[i];
            for (; j >= l && tin[j].b > tmp.b; j--) tin[j + 1] = tin[j];
            for (; j >= l && tin[j].b == tmp.b && tin[j].a > tmp.a; j--) tin[j + 1] = tin[j];
            tin[j + 1] = tmp;
        }
        return;
    }
    static struct listnode aux[ARR_SIZE];
    int i, j, k, mid = (l + r - 1) >> 1;
    merge_sort1(l, mid);
    merge_sort1(mid + 1, r);
    i = k = l, j = mid + 1;
    while (i <= mid && j <= r) {
        if (tin[i].b < tin[j].b) aux[k++] = tin[i++];
        else if (tin[i].b > tin[j].b) aux[k++] = tin[j++];
        else aux[k++] = (tin[i].a < tin[j].a)? tin[i++]: tin[j++];
    }
    j = r - mid + i;
    memcpy(tin + j, tin + i, (mid - i + 1) * sizeof(struct listnode));
    memcpy(tin + l, aux + l, (k - l) * sizeof(struct listnode));
}
*/

static inline void radix_sort3() {
    static struct listnode* res[ARR_SIZE];
    int i, j, count[1024] = {};
    for (i = 0; i < 30; i += 10) {
        for (j = 0; j < n; j++) count[(lst[j]->a >> i) & 1023]++;
        for (j = 1; j < 1024; j++) count[j] += count[j - 1];
        for (j = n - 1; j >= 0; j--) res[--count[(lst[j]->a >> i) & 1023]] = lst[j];
        for (j = 0; j < n; j++) lst[j] = res[j];
    }
}

/*
void merge_sort2(int l, int r) {
    if (r - l <= 48) {
        for (int i = l + 1; i <= r; i++) {
            int j = i - 1;
            struct listnode *tmp = lst[i];
            for (; j >= l && lst[j]->a > tmp->a; j--) lst[j + 1] = lst[j];
            lst[j + 1] = tmp;
        }
        return;
    }
    static struct listnode *aux[ARR_SIZE];
    int i, j, k, mid = (l + r - 1) >> 1;
    merge_sort2(l, mid);
    merge_sort2(mid + 1, r);
    i = k = l, j = mid + 1;
    while (i <= mid && j <= r) {
        aux[k++] = (lst[i]->a < lst[j]->a)? lst[i++]: lst[j++];
    }
    j = r - mid + i;
    memcpy(lst + j, lst + i, (mid - i + 1) * sizeof(struct listnode*));
    memcpy(lst + l, aux + l, (k - l) * sizeof(struct listnode*));
}
*/

int main() {
    int i, k, c, l, r, t, s = 0, p, q, u, res;
    input(n); input(m);
    for (i = 0; i < n; i++) input(tin[i].a);
    for (i = 0; i < n; i++) input(tin[i].b);
    for (i = 0; i < n; i++) {
        lst[i] = &tin[i];
        tin[i].i = i;
    }
    merge_sort1();
    radix_sort3();
    head->next = lst[0], tail = lst[n - 1];
    table[0].apt = tin, arr[lst[0]->i] = head;
    table[0].len = 1, map[0] = tin[0].b;
    for (i = 1; i < n; i++) {
        if (tin[i].b != tin[i - 1].b) {
            table[map_len].apt = tin + i;
            map[map_len++] = tin[i].b;
        }
        table[map_len - 1].len++;
        lst[i - 1]->next = lst[i];
        arr[lst[i]->i] = lst[i - 1];
    }
    while (m--) {
        input(q);
        if (q == 1) {
            input(c); input(l); input(r);
            k = get_index(c);
            res = (k == -1)? 0: query(k, r) - query(k, l - 1);
            output(res); write_char('\n');
        }
        else if (q == 2) {
            input(u);
            struct listnode *pre = arr[u], *cur = pre->next, *nxt = cur->next;
            if (nxt == NULL) continue;
            if (cur->b == nxt->b) {
                arr[u] = cur;
                arr[nxt->i] = pre;
                swap(cur->i, nxt->i);
                continue;
            }
            cur->next = nxt->next;
            pre->next = nxt;
            nxt->next = cur;
            arr[u] = nxt;
            arr[nxt->i] = pre;
            if (!cur->next) tail = cur;
            else arr[cur->next->i] = cur;
            swap(cur->a, nxt->a);
        }
        else {
            input(c); input(s); input(t);
            k = get_index(c), p = table[k].p;
            u = ((p)? p: table[k].len) - 1;
            int idx = table[k].apt[(s)? u: p].i;
            struct listnode *pre = arr[idx], *cur = pre->next;
            table[k].p += t - s;
            if (table[k].p < 0) table[k].p = table[k].len - 1;
            else if (table[k].p >= table[k].len) table[k].p = 0;
            if (t == 1) {
                cur->a = tail->a + 1;
                if (cur == tail) continue;
                arr[cur->i] = tail;
                arr[cur->next->i] = pre;
                pre->next = cur->next;
                cur->next = NULL;
                tail->next = cur;
                tail = cur;
            }
            else {
                cur->a = head->next->a - 1;
                if (pre == head) continue;
                arr[cur->i] = head;
                arr[head->next->i] = cur;
                if (!cur->next) tail = pre;
                else arr[cur->next->i] = pre;
                pre->next = cur->next;
                cur->next = head->next;
                head->next = cur;
            }
        }
    }
    write(1, write_buf, write_ptr);
    return 0;
}