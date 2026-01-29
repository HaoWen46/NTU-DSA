#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#define get_blk(x, y) (x[y].blk[x[y].p]-x[y].blk[x[y].p+1]-1)

struct rec {
    int p, cnt, len, blk[16];
} row[32], col[32];

int m, n;
bool board[32][32];

bool solve(int r, int c) {
    if (r == m) return true;
    if (n + row[r].cnt + 1 < c + row[r].blk[row[r].p]) return false;
    if (m + col[c].cnt + 1 < r + col[c].blk[col[c].p]) return false;
    int tr = r, tc = c;
    if (++tc == n) tr++, tc = 0;
    bool b1 = (row[r].p < row[r].len) && (row[r].cnt < get_blk(row, r));
    bool b2 = (col[c].p < col[c].len) && (col[c].cnt < get_blk(col, c));
    if (b1 && b2) {
        board[r][c] = true;
        row[r].cnt++, col[c].cnt++;
        if (solve(tr, tc)) return true;
        board[r][c] = false;
        if (row[r].cnt-- == 0) row[r].p--, row[r].cnt = get_blk(row, r) - 1;
        if (col[c].cnt-- == 0) col[c].p--, col[c].cnt = get_blk(col, c) - 1;
    }
    if (row[r].p < row[r].len && row[r].cnt == get_blk(row, r)) row[r].p++, row[r].cnt = 0;
    if (col[c].p < col[c].len && col[c].cnt == get_blk(col, c)) col[c].p++, col[c].cnt = 0;
    if (c + 1 == n && row[r].p != row[r].len) return false;
    if (r + 1 == m && col[c].p != col[c].len) return false;
    if (!row[r].cnt && !col[c].cnt && solve(tr, tc)) return true;
    return false;
}

static inline void input(int* x) {
    char ch = 0;
    while(ch < '0' || ch > '9') ch = getchar();
    while(ch >= '0' && ch <= '9'){
        *x = ((*x)<<1) + ((*x)<<3) + ch - '0';
        ch = getchar();
    }
}

int main() {
    int i, j; input(&m), input(&n);
    for (i = 0; i < m; i++) {
        input(&row[i].len);
        for (j = 0; j < row[i].len; j++) input(&row[i].blk[j]);
        while (j--) row[i].blk[j] += row[i].blk[j + 1] + 1;
    }
    for (i = 0; i < n; i++) {
        input(&col[i].len);
        for (j = 0; j < col[i].len; j++) input(&col[i].blk[j]);
        while (j--) col[i].blk[j] += col[i].blk[j + 1] + 1;
    }
    solve(0, 0);
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) fputc((board[i][j])? 'o': '_', stdout);
        fputc('\n', stdout);
    }
    return 0;
}