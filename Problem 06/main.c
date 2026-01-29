#include <stdio.h>
#include <unistd.h>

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
#define print(_str) do {\
    char *_p = _str;\
    while (*_p) write_char(*(_p++));\
} while (0)
/******************************************************************************************/

struct node {
    unsigned int chld, cost;
} company[1000000];

struct heap {
    int cost, due;
} _heap[1000000];

int n, m, total, order[1000000], len[1000000], root[1000000], dependency[1000000];
struct heap *pq[1000000];

#define swap(_t1, _t2) do {\
    struct heap _tmp = _t1;\
    _t1 = _t2, _t2 = _tmp;\
} while (0)

#define push(_pq, _idx, _x, _d) do {\
    int idx = len[_idx]++, parent = (idx - 1) >> 1;\
    _pq[idx].cost = _x, _pq[idx].due = _d;\
    struct heap _tmp = _pq[idx];\
    while (idx > 0 && _tmp.cost < _pq[parent].cost) {\
        _pq[idx] = _pq[parent];\
        idx = parent, parent = (parent - 1) >> 1;\
    }\
    _pq[idx] = _tmp;\
} while (0)

#define pop(_pq, _idx) do {\
    _pq[0] = _pq[--len[_idx]];\
    int u = len[_idx], v = u >> 1, idx = 0, left, right, smallest = 0, val;\
    struct heap _tmp = _pq[0];\
    while (idx < v) {\
        left = (idx << 1) + 1, right = left + 1, smallest = idx, val = _tmp.cost;\
        if (left < u && _pq[left].cost < val) smallest = left, val = _pq[left].cost;\
        if (right < u && _pq[right].cost < val) smallest = right, val = _pq[right].cost;\
        if (smallest == idx) break;\
        _pq[idx] = _pq[smallest];\
        idx = smallest;\
    }\
    _pq[smallest] = _tmp;\
} while (0)

int main() {
    unsigned int x;
    int i, t, k = 0, d, queue[1000000], front = 0, rear = 0;
    struct heap *p = _heap;
    input(n); input(m); input(total);
    for (i = 0; i < n; i++) pq[i] = p, p += m;
    for (i = 1; i < n; i++) {
        input(x); root[i] = x - 1;
        dependency[root[i]]++;
    }
    // topological sort
    for (i = 0; i < n; i++) {
        if (dependency[i] == 0) queue[rear++] = i;
    }
    while (front < rear) {
        if (--dependency[root[queue[front]]] == 0) queue[rear++] = root[queue[front]];
        order[k++] = queue[front++];
    }
    for (i = 0; i < n - 1; i++) company[root[order[i]]].chld += company[order[i]].chld + 1;
    for (k = 0; k < m; k++) {
        int ans = 0;
        for (i = 0; i < n; i++) {
            input(x); input(d);
            while (len[i] > 0 && pq[i][0].due < k) pop(pq[i], i);
            if (len[i] && x >= pq[i][0].cost && k + d <= pq[i][0].due) continue;
            push(pq[i], i, x, k + d);
        }
        for (i = 0; i < n; i++) {
            t = order[i], x = company[t].cost + pq[t][0].cost;
            company[root[t]].cost += x, company[t].cost = 0;
            if (company[root[t]].cost >= 2e9) company[root[t]].cost = 2e9;
            if (x <= total && ans < company[t].chld) ans = company[t].chld;
        }
        output(ans + 1);
        write_char('\n');
    }
    write(1, write_buf, write_ptr);
    return 0;
}