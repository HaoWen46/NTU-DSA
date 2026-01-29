#include <stdio.h>
#include <string.h>
#include <unistd.h>
#define isdigit(c) ((unsigned)((c)-'0') < 10)
#define div10(d) (429496730LLU*(d) >> 32)
#define MAX_SIZE 8192
#define min(_v1, _v2) (((_v1)<(_v2))?_v1:_v2)
#define max(_v1, _v2) (((_v1)>(_v2))?_v1:_v2)
#define swap(_t1, _t2) do {\
    short _tmp1 = _t1;\
    _t1 = _t2, _t2 = _tmp1;\
} while (0)

static char read_buf[MAX_SIZE], write_buf[MAX_SIZE];
static int read_ptr = MAX_SIZE, write_ptr = 0;

unsigned int n, m, map[1000001];
unsigned short visit[1000][1000];
short adj[1000][1000][8];

typedef struct pos {
    short x, y;
    unsigned char rev[4];
} pos;
pos adjs[1000][1000][4];

struct shp {
    int rank, toast;
} shop[1000][1000];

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
    static char ch = 0;\
    while (!isdigit(ch)) read_char(ch);\
    while (isdigit(ch)) {\
        _var = (_var << 1) + (_var << 3) + ch - '0';\
        read_char(ch);\
    }\
} while (0)

#define output(_var) do {\
    static char buf[16];\
    int x = _var, q = x, len = 0;\
    for (; q = div10(q); x = q) buf[len++] = x - ((q << 3) + (q << 1));\
    write_char(x - ((q << 3) + (q << 1)) + '0');\
    while (len--) write_char(buf[len] + '0');\
} while (0)

#define print(_str) do {\
    char *_p = _str;\
    while (*_p) write_char(*(_p++));\
} while (0)

#define init() do {\
    for (i = 0; i < n; i++) {\
        for (j = 0; j < m; j++) {\
            adj[i][j][0] = j - 1;\
            adj[i][j][1] = j + 1;\
            adj[i][j][2] = i - 1;\
            adj[i][j][3] = i + 1;\
        }\
    }\
} while (0)

int st[2][2000];

static inline int query(int t, int l, int r) {
    int res = 1e9;
    l += (t == 0)? m: n;
    r += (t == 0)? m: n;
    for (; l < r; l >>= 1, r >>= 1) {
        if (l & 1) res = min(res, st[t][l]), l++;
        if (r & 1) r--, res = min(res, st[t][r]);
    }
    return res;
}

static inline void update(int t, int p, int v) {
    st[t][p += ((t == 0)? m: n)] = v;
    while (p >>= 1) st[t][p] = min(st[t][p << 1], st[t][p << 1 | 1]);
}

#define training() do {\
    input(r); input(l); input(s);\
    int x = map[r] >> 10, y = map[r] & 1023;\
    update(1, x, k);\
    update(0, y, k);\
    while (l--) {\
        int low, high, mid, dist = 1e9;\
        short dl, dr, du, dd;
        r = 1e9;\
        low = -1, high = y - 1;\
        while (low < high) {\
            mid = (low + high + 1) >> 1;\
            if (query(0, mid, y) >= k) high = mid - 1;\
            else low = mid;\
        }\
        dl = high;\
        low = y + 1, high = m;\
        while (low < high) {\
            mid = (low + high) >> 1;\
            if (query(0, y + 1, mid + 1) >= k) low = mid + 1;\
            else high = mid;\
        }\
        dr = low;\
        low = -1, high = x - 1;\
        while (low < high) {\
            mid = (low + high + 1) >> 1;\
            if (query(1, mid, x) >= k) high = mid - 1;\
            else low = mid;\
        }\
        du = high;\
        low = x + 1, high = n;\
        while (low < high) {\
            mid = (low + high) >> 1;\
            if (query(1, x + 1, mid + 1) >= k) low = mid + 1;\
            else high = mid;\
        }\
        dd = low;\
        if (dl >= 0) {\
            if (y - dl < dist) dist = y - dl, r = shop[x][dl].rank;\
            else if (y - dl == dist) r = min(r, shop[x][dl].rank);\
        }\
        if (dr < m) {\
            if (dr - y < dist) dist = dr - y, r = shop[x][dr].rank;\
            else if (dr - y == dist) r = min(r, shop[x][dr].rank);\
        }\
        if (du >= 0) {\
            if (x - du < dist) dist = x - du, r = shop[du][y].rank;\
            else if (x - du == dist) r = min(r, shop[du][y].rank);\
        }\
        if (dd < n) {\
            if (dd - x < dist) dist = dd - x, r = shop[dd][y].rank;\
            else if (dd - x == dist) r = min(r, shop[dd][y].rank);\
        }\
        if (r == 1e9) break;\
        x = map[r] >> 10, y = map[r] & 1023;\
        if ((shop[x][y].toast -= s) <= 0) {\
            shop[x][y].toast = 0;\
            update(1, x, 1e9);\
            update(0, y, 1e9);\
        }\
        else {\
            update(1, x, k);\
            update(0, y, k);\
        }\
    }\
} while (0)

int main() {
    int i, j, k, T1, T2, R, l, r, s;
    input(n); input(m);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            input(r);
            shop[i][j].rank = r;
            map[r] = i << 10 | j;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            input(shop[i][j].toast);
        }
    }
    input(T1); input(R); input(T2); init();
    for (k = 1; k <= T1; k++) training();
    /*
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            adjs[i][j][0] = (pos){.x = i, .y = j - 1};
            adjs[i][j][1] = (pos){.x = i, .y = j + 1};
            adjs[i][j][2] = (pos){.x = i - 1, .y = j};
            adjs[i][j][3] = (pos){.x = i + 1, .y = j};
        }
    }
    */
    for (R += T1; k <= R; k++) {
        input(r); input(l); l >>= 1;
        /*
        short x = map[r] >> 10, y = map[r] & 1023, rev[4] = {};
        pos dl, dr, du, dd, d_tmp[4];
        dl.x = dr.x = du.x = dd.x = x;
        dl.y = dr.y = du.y = dd.y = y;
        for (i = 0; i < l; i++) {
            rev[0] ^= (rev[0])? adjs[dl.x][dl.y].rev[1]: adjs[dl.x][dl.y].rev[0];
            rev[1] ^= (rev[1])? adjs[dr.x][dr.y].rev[0]: adjs[dr.x][dr.y].rev[1];
            rev[2] ^= (rev[2])? adjs[du.x][du.y].rev[3]: adjs[du.x][du.y].rev[2];
            rev[3] ^= (rev[3])? adjs[dd.x][dd.y].rev[2]: adjs[dd.x][dd.y].rev[3];
            dl = (rev[0])? adjs[dl.x][dl.y][1]: adjs[dl.x][dl.y][0];
            dr = (rev[1])? adjs[dr.x][dr.y][0]: adjs[dr.x][dr.y][1];
            du = (rev[2])? adjs[du.x][du.y][3]: adjs[du.x][du.y][2];
            dd = (rev[3])? adjs[dd.x][dd.y][2]: adjs[dd.x][dd.y][3];
        }
        l >>= 1, memset(rev, 0, 8);
        d_tmp[0] = dl, d_tmp[1] = dr, d_tmp[2] = du, d_tmp[3] = dd;
        for (i = 0; i <= l; i++) {
            if (rev[0]) {

            }
            else {
                
            }
            rev[0] ^= (rev[0])? adjs[dl.x][dl.y].rev[3]: adjs[dl.x][dl.y].rev[2];
            rev[1] ^= (rev[1])? adjs[dr.x][dr.y].rev[2]: adjs[dr.x][dr.y].rev[3];
            rev[2] ^= (rev[2])? adjs[du.x][du.y].rev[1]: adjs[du.x][du.y].rev[0];
            rev[3] ^= (rev[3])? adjs[dd.x][dd.y].rev[0]: adjs[dd.x][dd.y].rev[1];
        }
        for (i = 0; i <= l; i++) {
            rev[0] ^= (rev[0])? :
            rev[1] ^= (rev[1])? :
            rev[2] ^= (rev[2])? :
            rev[3] ^= (rev[3])? :
        }
        */
    }
    /*
    init();
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (shop[i][j].toast) continue;
            short dl, dr, du, dd;
            if ((dl = adj[i][j][0]) >= 0) {
                adj[i][dl][1] = adj[i][j][1];
            }
            if ((dr = adj[i][j][1]) < m) {
                adj[i][dr][0] = adj[i][j][0];
            }
            if ((du = adj[i][j][2]) >= 0) {
                adj[du][j][3] = adj[i][j][3];
            }
            if ((dd = adj[i][j][3]) < n) {
                adj[dd][j][2] = adj[i][j][2];
            }
        }
    }
    */
    for (T2 += R; k <= T2; k++) training();
    for (i = 0; i < n; i++) {
        output(shop[i][0].toast);
        for (j = 1; j < m; j++) {
            write_char(' ');
            output(shop[i][j].toast);
        }
        write_char('\n');
    }
    write(1, write_buf, write_ptr);
    return 0;
}