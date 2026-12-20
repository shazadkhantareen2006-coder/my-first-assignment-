#include <iostream>
using namespace std;

// ================= own text functions =================
int len(const char *s) { int n = 0; while (s[n]) n++; return n; }
bool same(const char *a, const char *b) {
    int i = 0;
    while (a[i] && a[i] == b[i]) i++;
    return a[i] == b[i];
}
void copyText(char *to, const char *from) { int i = 0; while ((to[i] = from[i])) i++; }
void upper(char *s) { for (int i = 0; s[i]; i++) if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32; }
int splitWords(char *line, char w[][101]) {
    int cnt = 0, i = 0;
    while (line[i] && cnt < 10) {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') i++;
        if (!line[i]) break;
        int j = 0;
        while (line[i] && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            if (j < 100) w[cnt][j++] = line[i];
            i++;
        }
        w[cnt][j] = 0;
        cnt++;
    }
    return cnt;
}
long long toNum(const char *s) {          // -1 = bad number
    int L = len(s);
    if (L == 0 || L > 9) return -1;
    long long v = 0;
    for (int i = 0; i < L; i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        v = v * 10 + (s[i] - '0');
    }
    return v;
}

// ================= random numbers and signature =================
long long nextRandom(long long &state) { state = (state * 48271) % 2147483647; return state; }
long long rnd(long long &state, int lo, int hi) { return lo + nextRandom(state) % (hi - lo + 1); }
void startPart(long long &state, int id, int p) {
    state = (long long)id * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}
const long long MOD = 1000000007, WM = 1000003;
long long S = 0, sig[7];
void add(long long x) { S = (S * 31 + x) % MOD; }
int myAbs(int x) { return x < 0 ? -x : x; }
char nameOf(int k) { return k < 26 ? 'A' + k : 'a' + (k - 26); }

// ================= global data =================
int ID, idSet = 0;
int N, PCT, VAR, M, QCAP, R, C, SM, DIR, KW, KB, NR, K;

// Part 1
int typeNo[100], msize[100], L1c[100], L2c[100], num[100], LR[100], LC[100];
long long d[100], D;
char letter[5] = {' ', 'H', 'S', 'R', 'F'};
// Part 2
long long V, pa[100], pb[100], pc[100];
// Part 4
const char *orders[8] = {"NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"};
int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
int h[50][50], rain[50][50], nxtR[50][50], nxtC[50][50], memR[50][50], memC[50][50];
bool well[50][50], rock[50][50];
long long callsMem, callsNo;
int bsn[50][50], nsink, sinkR[2500], sinkC[2500], bCells[2500];
long long bWater[2500];
// Part 3
int tn, cap, tS[100], tP[100], suf[101], cur[100], best[100], bestP, bestL;
long long calls;
// Part 5
const int MX = 20;
int pm, pu[200], pv[200];
long long A[MX][MX], mulCount, detCalls, groups, plansFound;
bool chosenPipe[200], vis[MX];

// ================= Part 0 =================
void part0(bool show) {
    N = 12 + ID % 7;        PCT = 40 + ID % 31;       VAR = ID % 2;
    M = 10 + ID % 6;        QCAP = 12000 + 500 * (ID % 13);
    R = 12 + ID % 5;        C = 16 + (ID / 10) % 7;   SM = 5 + (ID / 100) % 3;
    DIR = ID % 8;           KW = 2 + (ID / 1000) % 3; KB = 3 + (ID / 10000) % 4;
    NR = 6 + (ID / 7) % 3;  K = 20 + ID % 11;
    int p[13] = {N, PCT, VAR, M, QCAP, R, C, SM, DIR, KW, KB, NR, K};
    S = 0;
    for (int i = 0; i < 13; i++) add(p[i]);
    sig[0] = S;
    if (show) {
        cout << "ID=" << ID << " N=" << N << " PCT=" << PCT << " VAR=" << VAR << " M=" << M
             << " Q=" << QCAP << endl;
        cout << "R=" << R << " C=" << C << " SM=" << SM << " DIR=" << DIR << " KW=" << KW
             << " KB=" << KB << " NR=" << NR << " K=" << K << endl;
        cout << "P0 SIGNATURE = " << S << endl;
    }
}

// ================= Part 1 =================
void part1(bool show) {
    long long state;
    startPart(state, ID, 1);
    int lo[5] = {0, 50, 200, 300, 5}, hi[5] = {0, 400, 1500, 6000, 60};
    int lit[5] = {0, 120, 20, 75, 3000};
    for (int i = 0; i < N; i++) {
        int t = rnd(state, 1, 100), k;
        if (t <= 8) k = 1; else if (t <= 20) k = 2; else if (t <= 40) k = 4; else k = 3;
        typeNo[i] = k;
        msize[i] = rnd(state, lo[k], hi[k]);
        bool dup;
        do {
            L1c[i] = 'A' + rnd(state, 0, 25);
            L2c[i] = 'A' + rnd(state, 0, 25);
            num[i] = rnd(state, 100, 999);
            dup = false;
            for (int j = 0; j < i; j++)
                if (L1c[j] == L1c[i] && L2c[j] == L2c[i] && num[j] == num[i]) dup = true;
        } while (dup);
        LR[i] = rnd(state, 0, 99);
        LC[i] = rnd(state, 0, 99);
        d[i] = (long long)msize[i] * lit[k];
    }
    D = 0;
    for (int i = 0; i < N; i++) D += d[i];
    S = 0;
    for (int i = 0; i < N; i++) {
        add(typeNo[i]); add(msize[i]); add(L1c[i]); add(L2c[i]); add('-');
        add('0' + num[i] / 100); add('0' + (num[i] / 10) % 10); add('0' + num[i] % 10);
        add(LR[i]); add(LC[i]); add(d[i]);
    }
    add(D);
    sig[1] = S;
    if (show) {
        cout << "No Code Type Size Demand Location\n";
        for (int i = 0; i < N; i++)
            cout << i + 1 << " " << char(L1c[i]) << char(L2c[i]) << "-" << num[i] << " "
                 << letter[typeNo[i]] << " " << msize[i] << " " << d[i]
                 << " (" << LR[i] << ", " << LC[i] << ")\n";
        for (int k = 1; k <= 4; k++) {
            int cnt = 0; long long tot = 0;
            for (int i = 0; i < N; i++) if (typeNo[i] == k) { cnt++; tot += d[i]; }
            cout << letter[k] << ": count = " << cnt << ", total demand = " << tot << endl;
        }
        cout << "Total demand D = " << D << endl;
        cout << "P1 SIGNATURE = " << S << endl;
    }
}

// ================= Part 2 =================
bool before(int i, int j) {
    if (typeNo[i] != typeNo[j]) return typeNo[i] < typeNo[j];
    if (d[i] != d[j]) return VAR == 0 ? d[i] < d[j] : d[i] > d[j];
    return i < j;
}
void policyB(long long a[], int use[], long long Vx, long long Dx) {
    long long rem[100], sum = 0;
    int given[100];
    for (int i = 0; i < N; i++) {
        a[i] = 0; rem[i] = 0; given[i] = 0;
        if (use[i]) { a[i] = Vx * d[i] / Dx; rem[i] = Vx * d[i] % Dx; sum += a[i]; }
    }
    long long left = Vx - sum;
    for (long long k = 0; k < left; k++) {
        int bi = -1;
        for (int i = 0; i < N; i++)
            if (use[i] && !given[i] && (bi == -1 || rem[i] > rem[bi])) bi = i;
        a[bi]++; given[bi] = 1;
    }
}
void measures(long long a[], long long m[4]) {
    long long full = 0, zero = 0, mn = 100, sum = 0;
    for (int i = 0; i < N; i++) {
        if (a[i] == d[i]) full++;
        if (a[i] == 0) zero++;
        long long p = a[i] * 100 / d[i];
        if (p < mn) mn = p;
        sum += p;
    }
    m[0] = full; m[1] = zero; m[2] = mn; m[3] = sum / N;
}
void part2(bool show) {
    V = D * PCT / 100;
    int ord[100];
    for (int i = 0; i < N; i++) ord[i] = i;
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (before(ord[j + 1], ord[j])) { int t = ord[j]; ord[j] = ord[j + 1]; ord[j + 1] = t; }
    long long left = V;
    for (int k = 0; k < N; k++) {
        int i = ord[k];
        if (left >= d[i]) { pa[i] = d[i]; left -= d[i]; } else { pa[i] = left; left = 0; }
    }
    int all[100];
    for (int i = 0; i < N; i++) all[i] = 1;
    policyB(pb, all, V, D);
    // Policy C: hospitals first, the rest by the same percentage
    long long hosp = 0;
    for (int i = 0; i < N; i++) if (typeNo[i] == 1) hosp += d[i];
    if (hosp <= V) {
        int others[100];
        for (int i = 0; i < N; i++) others[i] = (typeNo[i] != 1);
        policyB(pc, others, V - hosp, D - hosp);
        for (int i = 0; i < N; i++) if (typeNo[i] == 1) pc[i] = d[i];
    } else for (int i = 0; i < N; i++) pc[i] = pa[i];

    long long mA[4], mB[4], mC[4];
    measures(pa, mA); measures(pb, mB); measures(pc, mC);
    long long srt[100];
    for (int i = 0; i < N; i++) srt[i] = d[i];
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (srt[j] > srt[j + 1]) { long long t = srt[j]; srt[j] = srt[j + 1]; srt[j + 1] = t; }

    S = 0;
    add(V);
    for (int i = 0; i < N; i++) add(pa[i]);
    for (int i = 0; i < N; i++) add(pb[i]);
    for (int i = 0; i < 4; i++) add(mA[i]);
    for (int i = 0; i < 4; i++) add(mB[i]);
    if (show) {
        cout << "V = " << V << "\nPolicy A order:";
        for (int k = 0; k < N; k++) cout << " " << ord[k] + 1;
        cout << "\nNo Demand A B C\n";
        for (int i = 0; i < N; i++)
            cout << i + 1 << " " << d[i] << " " << pa[i] << " " << pb[i] << " " << pc[i] << endl;
        cout << "    FULL ZERO MIN% AVG%\n";
        cout << "A: " << mA[0] << " " << mA[1] << " " << mA[2] << " " << mA[3] << endl;
        cout << "B: " << mB[0] << " " << mB[1] << " " << mB[2] << " " << mB[3] << endl;
        cout << "C: " << mC[0] << " " << mC[1] << " " << mC[2] << " " << mC[3] << endl;
    }
    long long X[3] = {V / N, 50000, 250000};
    for (int q = 0; q < 3; q++) {
        int l = 0, hh = N, binC = 0;
        while (l < hh) {
            int mid = (l + hh) / 2;
            binC++;
            if (srt[mid] <= X[q]) l = mid + 1; else hh = mid;
        }
        int pos = 0, linC = 0;
        while (pos < N) { linC++; if (srt[pos] > X[q]) break; pos++; }
        if (show)
            cout << "X=" << X[q] << " binary: " << l << " (" << binC << " comparisons) linear: "
                 << pos << " (" << linC << " comparisons)\n";
        add(X[q]); add(l); add(binC); add(linC);
    }
    sig[2] = S;
    if (show) cout << "P2 SIGNATURE = " << S << endl;
}

// ================= Part 3 =================
void go(int i, int L, int P, int ver) {
    calls++;
    if (ver == 3 && P + suf[i] < bestP) return;
    if (i == tn) {
        if (L <= cap && (P > bestP || (P == bestP && L < bestL))) {
            bestP = P; bestL = L;
            for (int k = 0; k < tn; k++) best[k] = cur[k];
        }
        return;
    }
    if (ver == 1 || L + tS[i] <= cap) {
        cur[i] = 1;
        go(i + 1, L + tS[i], P + tP[i], ver);
        cur[i] = 0;
    }
    go(i + 1, L, P, ver);
}
void runSearch(int count, int capacity, int ver) {
    tn = count; cap = capacity;
    suf[tn] = 0;
    for (int i = tn - 1; i >= 0; i--) suf[i] = suf[i + 1] + tP[i];
    bestP = 0; bestL = 0; calls = 0;
    for (int i = 0; i < 100; i++) { best[i] = 0; cur[i] = 0; }
    go(0, 0, 0, ver);
}
void part3(bool show) {
    long long state;
    startPart(state, ID, 3);
    for (int j = 0; j < M; j++) { tS[j] = rnd(state, 10, 90) * 100; tP[j] = rnd(state, 1, 9); }
    if (show) {
        cout << "Requests:\n";
        for (int j = 0; j < M; j++) cout << j + 1 << ": " << tS[j] << " L, priority " << tP[j] << endl;
    }
    long long c[4];
    int chosen[100], resP = 0, resL = 0;
    bool ok = true;
    for (int ver = 1; ver <= 3; ver++) {
        runSearch(M, QCAP, ver);
        c[ver] = calls;
        if (ver == 1) {
            resP = bestP; resL = bestL;
            for (int k = 0; k < M; k++) chosen[k] = best[k];
        } else {
            if (bestP != resP || bestL != resL) ok = false;
            for (int k = 0; k < M; k++) if (chosen[k] != best[k]) ok = false;
        }
    }
    if (show) {
        cout << "Best group:";
        for (int k = 0; k < M; k++) if (chosen[k]) cout << " " << k + 1;
        cout << "\nLitres = " << resL << ", priority = " << resP << endl;
        cout << "Calls: V1 = " << c[1] << ", V2 = " << c[2] << ", V3 = " << c[3] << endl;
        cout << "SAME ANSWER IN ALL VERSIONS: " << (ok ? "YES" : "NO") << endl;
    }
    int Q4 = (tS[0] + tS[1] + tS[2] + tS[3]) / 2;
    runSearch(4, Q4, 2);
    if (show) {
        cout << "Small test: Q4 = " << Q4 << ", best group:";
        for (int k = 0; k < 4; k++) if (best[k]) cout << " " << k + 1;
        cout << ", litres = " << bestL << ", priority = " << bestP << ", calls = " << calls << endl;
    }
    S = 0;
    for (int j = 0; j < M; j++) { add(tS[j]); add(tP[j]); }
    for (int k = 0; k < M; k++) if (chosen[k]) add(k + 1);
    add(resP); add(resL); add(c[1]); add(c[2]); add(c[3]); add(Q4);
    for (int k = 0; k < 4; k++) if (best[k]) add(k + 1);
    add(bestP); add(bestL); add(calls);
    sig[3] = S;
    if (show) cout << "P3 SIGNATURE = " << S << endl;
}

// ================= Part 4 =================
int dirIndex(char ch) { return ch == 'N' ? 0 : ch == 'E' ? 1 : ch == 'S' ? 2 : 3; }
void findNext() {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            nxtR[i][j] = nxtC[i][j] = -1;
            if (rock[i][j] || well[i][j]) continue;
            int bh = h[i][j];
            for (int k = 0; k < 4; k++) {
                int dd = dirIndex(orders[DIR][k]);
                int ni = i + dr[dd], nj = j + dc[dd];
                if (ni < 0 || nj < 0 || ni >= R || nj >= C || rock[ni][nj]) continue;
                if (h[ni][nj] < bh) { bh = h[ni][nj]; nxtR[i][j] = ni; nxtC[i][j] = nj; }
            }
        }
}
void sinkMem(int r, int c, int &sr, int &sc) {
    callsMem++;
    if (memR[r][c] != -1) { sr = memR[r][c]; sc = memC[r][c]; return; }
    if (nxtR[r][c] == -1) { sr = r; sc = c; }
    else sinkMem(nxtR[r][c], nxtC[r][c], sr, sc);
    memR[r][c] = sr; memC[r][c] = sc;
}
void sinkNo(int r, int c, int &sr, int &sc) {
    callsNo++;
    if (nxtR[r][c] == -1) { sr = r; sc = c; }
    else sinkNo(nxtR[r][c], nxtC[r][c], sr, sc);
}
void analyze(bool isMap, bool show) {
    findNext();
    callsMem = callsNo = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) memR[i][j] = memC[i][j] = -1;
    int a, b;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (!rock[i][j]) { sinkMem(i, j, a, b); sinkNo(i, j, a, b); }
    nsink = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (!rock[i][j] && nxtR[i][j] == -1) { sinkR[nsink] = i; sinkC[nsink] = j; nsink++; }
    for (int x = 0; x < nsink - 1; x++)
        for (int y = 0; y < nsink - 1 - x; y++) {
            int r1 = sinkR[y], c1 = sinkC[y], r2 = sinkR[y + 1], c2 = sinkC[y + 1];
            bool sw;
            if (h[r1][c1] != h[r2][c2]) sw = h[r1][c1] > h[r2][c2];
            else if (r1 != r2) sw = r1 > r2;
            else sw = c1 > c2;
            if (sw) {
                int t = sinkR[y]; sinkR[y] = sinkR[y + 1]; sinkR[y + 1] = t;
                t = sinkC[y]; sinkC[y] = sinkC[y + 1]; sinkC[y + 1] = t;
            }
        }
    int sid[50][50];
    for (int k = 0; k < nsink; k++) { sid[sinkR[k]][sinkC[k]] = k; bCells[k] = 0; bWater[k] = 0; }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (rock[i][j]) { bsn[i][j] = -1; continue; }
            int k = sid[memR[i][j]][memC[i][j]];
            bsn[i][j] = k;
            bCells[k]++;
            bWater[k] += (long long)rain[i][j] * 200;
        }
    if (isMap) {
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) add(rock[i][j] ? '#' : nameOf(bsn[i][j]));
        for (int k = 0; k < nsink; k++) { add(sinkR[k]); add(sinkC[k]); add(bCells[k]); add(bWater[k]); }
        add(callsMem); add(callsNo);
    }
    if (!show) return;
    if (isMap) {
        cout << "Height map:\n";
        for (int i = 0; i < R; i++) { for (int j = 0; j < C; j++) cout << h[i][j] << " "; cout << endl; }
    }
    cout << "Flow map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            char ch;
            if (rock[i][j]) ch = '#';
            else if (well[i][j]) ch = 'W';
            else if (nxtR[i][j] == -1) ch = 'o';
            else if (nxtR[i][j] < i) ch = '^';
            else if (nxtR[i][j] > i) ch = 'v';
            else if (nxtC[i][j] > j) ch = '>';
            else ch = '<';
            cout << ch << " ";
        }
        cout << endl;
    }
    cout << "Basin map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << (rock[i][j] ? '#' : nameOf(bsn[i][j])) << " ";
        cout << endl;
    }
    cout << "Basin Sink(r,c) Height Type Cells Water\n";
    for (int k = 0; k < nsink; k++)
        cout << nameOf(k) << " (" << sinkR[k] << "," << sinkC[k] << ") " << h[sinkR[k]][sinkC[k]] << " "
             << (well[sinkR[k]][sinkC[k]] ? "WELL" : "NATURAL") << " " << bCells[k] << " " << bWater[k] << endl;
    cout << "Calls with memory: " << callsMem << "\nCalls without memory: " << callsNo << endl;
}
void part4(bool show) {
    long long state;
    startPart(state, ID, 4);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { h[i][j] = rnd(state, 0, 499); well[i][j] = rock[i][j] = false; }
    for (int round = 0; round < SM; round++) {
        int nw[50][50];
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) {
                int sum = h[i][j], cnt = 1;
                for (int k = 0; k < 4; k++) {
                    int ni = i + dr[k], nj = j + dc[k];
                    if (ni >= 0 && nj >= 0 && ni < R && nj < C) { sum += h[ni][nj]; cnt++; }
                }
                nw[i][j] = sum / cnt;
            }
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) h[i][j] = nw[i][j];
    }
    int cr = rnd(state, 0, R - 1), cc = rnd(state, 0, C - 1);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
    for (int k = 0; k < KW + KB; k++) {
        int r, c;
        do { r = rnd(state, 0, R - 1); c = rnd(state, 0, C - 1); } while (well[r][c] || rock[r][c]);
        if (k < KW) well[r][c] = true; else rock[r][c] = true;
    }
    int stR = rnd(state, 0, R - 1), stC = rnd(state, 0, C - 1), P = rnd(state, 60, 120);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            int v = P - 6 * (myAbs(i - stR) + myAbs(j - stC));
            rain[i][j] = (v < 0 || rock[i][j]) ? 0 : v;
        }
    S = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) add(h[i][j]);
    analyze(true, show);
    sig[4] = S;
    if (show) cout << "P4 SIGNATURE = " << S << endl;
}

// ================= Part 5 =================
void mul(long long X[MX][MX], long long Y[MX][MX], long long Z[MX][MX]) {
    long long T[MX][MX];
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) {
            long long s = 0;
            for (int k = 0; k < NR; k++) s = (s + X[i][k] * Y[k][j]) % WM;
            T[i][j] = s;
        }
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) Z[i][j] = T[i][j];
    mulCount++;
}
void power(long long k, long long res[MX][MX]) {
    if (k == 1) { for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) res[i][j] = A[i][j]; return; }
    long long H[MX][MX];
    power(k / 2, H);
    mul(H, H, res);
    if (k % 2 == 1) mul(res, A, res);
}
long long det(long long mt[MX][MX], int s) {
    detCalls++;
    if (s == 1) return mt[0][0];
    long long total = 0;
    for (int col = 0; col < s; col++) {
        long long sub[MX][MX];
        for (int i = 1; i < s; i++) {
            int cc = 0;
            for (int j = 0; j < s; j++) if (j != col) sub[i - 1][cc++] = mt[i][j];
        }
        long long dd = det(sub, s - 1);
        if (col % 2 == 0) total += mt[0][col] * dd; else total -= mt[0][col] * dd;
    }
    return total;
}
void visit(int u) {
    vis[u] = true;
    for (int e = 0; e < pm; e++) {
        if (!chosenPipe[e]) continue;
        if (pu[e] == u && !vis[pv[e]]) visit(pv[e]);
        else if (pv[e] == u && !vis[pu[e]]) visit(pu[e]);
    }
}
void choose(int idx, int cnt) {
    if (cnt == NR - 1) {
        groups++;
        for (int i = 0; i < NR; i++) vis[i] = false;
        visit(0);
        bool all = true;
        for (int i = 0; i < NR; i++) if (!vis[i]) all = false;
        if (all) plansFound++;
        return;
    }
    if (idx == pm || cnt + (pm - idx) < NR - 1) return;
    chosenPipe[idx] = true;  choose(idx + 1, cnt + 1);
    chosenPipe[idx] = false; choose(idx + 1, cnt);
}
void countPlans(long long &byDet, long long &dc2, long long &g, long long &byTry) {
    long long L[MX][MX];
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) {
            if (i == j) { int deg = 0; for (int k = 0; k < NR; k++) deg += A[i][k]; L[i][j] = deg; }
            else L[i][j] = A[i][j] ? -1 : 0;
        }
    detCalls = 0;
    byDet = det(L, NR - 1);
    dc2 = detCalls;
    groups = plansFound = 0;
    for (int e = 0; e < pm; e++) chosenPipe[e] = false;
    choose(0, 0);
    g = groups; byTry = plansFound;
}
void makePipeList() {
    pm = 0;
    for (int u = 0; u < NR; u++)
        for (int v = u + 1; v < NR; v++)
            if (A[u][v]) { pu[pm] = u; pv[pm] = v; pm++; }
}
void part5(bool show) {
    long long state;
    startPart(state, ID, 5);
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) A[i][j] = 0;
    for (int u = 0; u < NR; u++)
        for (int v = u + 1; v < NR; v++)
            if (rnd(state, 1, 100) <= 40) A[u][v] = A[v][u] = 1;
    for (int v = 1; v < NR; v++) {
        bool has = false;
        for (int u = 0; u < v; u++) if (A[u][v]) has = true;
        if (!has) A[v - 1][v] = A[v][v - 1] = 1;
    }
    makePipeList();
    long long A2[MX][MX], W1[MX][MX], W[MX][MX];
    mulCount = 0;
    mul(A, A, A2);
    mulCount = 0;
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) W1[i][j] = A[i][j];
    for (int k = 1; k < K; k++) mul(W1, A, W1);
    long long mult1 = mulCount;
    mulCount = 0;
    power(K, W);
    long long mult2 = mulCount;
    bool ok = true;
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) if (W[i][j] != W1[i][j]) ok = false;
    long long byDet, dc2, g, byTry;
    countPlans(byDet, dc2, g, byTry);
    if (show) {
        cout << pm << " pipes:";
        for (int e = 0; e < pm; e++) cout << " " << char('A' + pu[e]) << char('A' + pv[e]);
        cout << "\nMatrix A:\n";
        for (int i = 0; i < NR; i++) { for (int j = 0; j < NR; j++) cout << A[i][j] << " "; cout << endl; }
        cout << "Diagonal of A^2:";
        for (int i = 0; i < NR; i++) cout << " " << A2[i][i];
        cout << "\nPipes at each reservoir:";
        for (int i = 0; i < NR; i++) { int deg = 0; for (int j = 0; j < NR; j++) deg += A[i][j]; cout << " " << deg; }
        cout << "\nMatrix W = A^" << K << " (mod 1000003):\n";
        for (int i = 0; i < NR; i++) { for (int j = 0; j < NR; j++) cout << W[i][j] << " "; cout << endl; }
        cout << "Multiplications: Method 1 = " << mult1 << ", Method 2 = " << mult2
             << (ok ? " (same matrix)" : " (DIFFERENT!)") << endl;
        cout << "Plans by determinant: " << byDet << ", det calls: " << dc2 << endl;
        cout << "Plans by trying groups: " << byTry << ", groups checked: " << g << endl;
    }
    S = 0;
    add(NR); add(pm);
    for (int e = 0; e < pm; e++) { add(pu[e]); add(pv[e]); }
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) add(W[i][j]);
    add(mult1); add(mult2); add(byDet); add(dc2); add(g); add(byTry);
    sig[5] = S;
    if (show) cout << "P5 SIGNATURE = " << S << endl;
}

// ================= Part 6 =================
void part6(bool show) {
    // ---- SMS report ----
    char rep[3000];
    int L = 0;
    const char *pre = "KAREZ";
    for (int i = 0; pre[i]; i++) rep[L++] = pre[i];
    char dg[6];
    int x = ID;
    for (int k = 5; k >= 0; k--) { dg[k] = '0' + x % 10; x /= 10; }
    for (int k = 0; k < 6; k++) rep[L++] = dg[k];
    rep[L++] = ':';
    for (int i = 0; i < R; i++) {
        if (i > 0) rep[L++] = '/';
        int j = 0;
        while (j < C) {
            char ch = rock[i][j] ? '#' : nameOf(bsn[i][j]);
            int cnt = 0;
            while (j < C && (rock[i][j] ? '#' : nameOf(bsn[i][j])) == ch) { cnt++; j++; }
            if (cnt > 1) {
                char tmp[12]; int t = 0;
                while (cnt > 0) { tmp[t++] = '0' + cnt % 10; cnt /= 10; }
                while (t > 0) rep[L++] = tmp[--t];
            }
            rep[L++] = ch;
        }
    }
    rep[L] = 0;
    int sms = (L + 159) / 160;
    long long hash = 0;
    for (int i = 0; i < L; i++) hash = (hash * 131 + rep[i]) % MOD;

    // ---- decode and compare ----
    char dec[50][50];
    int rowLen[50];
    for (int i = 0; i < 50; i++) rowLen[i] = 0;
    int r = 0, c = 0, count = 0, pos = 12;
    while (rep[pos]) {
        char ch = rep[pos];
        if (ch >= '0' && ch <= '9') count = count * 10 + (ch - '0');
        else if (ch == '/') { rowLen[r] = c; r++; c = 0; count = 0; }
        else {
            int times = count == 0 ? 1 : count;
            for (int t = 0; t < times; t++) { if (r < 50 && c < 50) dec[r][c] = ch; c++; }
            count = 0;
        }
        pos++;
    }
    rowLen[r] = c;
    bool ok = (r + 1 == R);
    for (int i = 0; ok && i < R; i++) {
        if (rowLen[i] != C) ok = false;
        for (int j = 0; ok && j < C; j++)
            if (dec[i][j] != (rock[i][j] ? '#' : nameOf(bsn[i][j]))) ok = false;
    }

    // ---- basin supply ----
    int mb[100];
    long long got[100], tmp[100];
    for (int i = 0; i < N; i++) {
        int rr = LR[i] * R / 100, cc = LC[i] * C / 100;
        mb[i] = rock[rr][cc] ? -1 : bsn[rr][cc];
        got[i] = 0;
    }
    long long delivered = 0, left = 0;
    for (int k = 0; k < nsink; k++) {
        int use[100], cnt = 0;
        long long dem = 0;
        for (int i = 0; i < N; i++) {
            use[i] = (mb[i] == k);
            if (use[i]) { cnt++; dem += d[i]; }
        }
        if (cnt == 0) left += bWater[k];
        else if (dem <= bWater[k]) {
            for (int i = 0; i < N; i++) if (use[i]) got[i] = d[i];
            left += bWater[k] - dem;
        } else {
            policyB(tmp, use, bWater[k], dem);
            for (int i = 0; i < N; i++) if (use[i]) got[i] = tmp[i];
        }
    }
    int cutOff = 0;
    for (int i = 0; i < N; i++) { delivered += got[i]; if (mb[i] == -1) cutOff++; }

    S = 0;
    add(L); add(sms); add(hash);
    for (int i = 0; i < N; i++) { add(mb[i] < 0 ? '#' : nameOf(mb[i])); add(got[i]); }
    add(delivered); add(left);
    sig[6] = S;

    if (show) {
        cout << "Report: " << rep << endl;
        cout << "Length = " << L << ", SMS needed = " << sms << ", hash = " << hash << endl;
        cout << "ROUND TRIP: " << (ok ? "OK" : "FAILED") << endl;
        cout << "No Code Basin Demand Received Percent\n";
        for (int i = 0; i < N; i++)
            cout << i + 1 << " " << char(L1c[i]) << char(L2c[i]) << "-" << num[i] << " "
                 << (mb[i] < 0 ? '#' : nameOf(mb[i])) << " " << d[i] << " " << got[i] << " "
                 << got[i] * 100 / d[i] << "%\n";
        cout << "Litres delivered: " << delivered << endl;
        cout << "Mohallas cut off: " << cutOff << endl;
        cout << "Water left in basins: " << left << endl;
        cout << "P6 SIGNATURE = " << S << endl;
    }
}

// ================= control room =================
void computeAll() {
    part0(false); part1(false); part2(false); part3(false);
    part4(false); part5(false); part6(false);
}
void printSigs() {
    S = 0;
    for (int i = 0; i < 7; i++) { cout << "P" << i << " SIGNATURE = " << sig[i] << endl; add(sig[i]); }
    cout << "FINAL SIGNATURE = " << S << endl;
}
int cmdNo(const char *w) {
    const char *names[15] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES", "REPORT",
                             "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};
    for (int i = 0; i < 15; i++) if (same(w, names[i])) return i + 1;
    return 0;
}

int main() {
    char line[101], up[101], w[10][101];
    while (cin.getline(line, 101)) {
        copyText(up, line);
        upper(up);
        int cnt = splitWords(up, w);
        if (cnt == 0) continue;
        cout << ">> " << line << endl;
        int cmd = cmdNo(w[0]);
        if (cmd == 0) { cout << "ERROR: unknown command\n"; continue; }
        if (cmd == 15) break;
        if (cmd == 14) {
            cout << "ID n | PARAMS | PEOPLE | SHARE | TANKER | MAP | PIPES | REPORT | FIND code\n"
                 << "TESTMAP r c | TESTPIPES n m | ALL | SIGN | HELP | QUIT\n";
            continue;
        }
        if (cmd == 1) {
            if (cnt < 2) { cout << "ERROR: missing value\n"; continue; }
            long long v = toNum(w[1]);
            if (v < 0) { cout << "ERROR: bad number\n"; continue; }
            if (v > 999999) { cout << "ERROR: ID must be from 0 to 999999\n"; continue; }
            ID = (int)v; idSet = 1;
            computeAll();
            part0(true);
            continue;
        }
        if (!idSet) { cout << "ERROR: give ID first\n"; continue; }
        switch (cmd) {
        case 2: part0(true); break;
        case 3: part1(true); break;
        case 4: part2(true); break;
        case 5: part3(true); break;
        case 6: part4(true); break;
        case 7: part5(true); break;
        case 8: part6(true); break;
        case 9: {
            if (cnt < 2) { cout << "ERROR: missing value\n"; break; }
            int found = -1;
            if (len(w[1]) == 6 && w[1][2] == '-')
                for (int i = 0; i < N; i++)
                    if (w[1][0] == L1c[i] && w[1][1] == L2c[i] && toNum(w[1] + 3) == num[i]) found = i;
            if (found < 0) cout << "NOT FOUND\n";
            else cout << "Mohalla " << found + 1 << ": " << w[1] << ", type " << letter[typeNo[found]]
                      << ", size " << msize[found] << ", demand " << d[found]
                      << ", location (" << LR[found] << ", " << LC[found] << ")\n";
            break;
        }
        case 10: {
            if (cnt < 3) { cout << "ERROR: missing value\n"; break; }
            long long r = toNum(w[1]), c = toNum(w[2]);
            if (r < 1 || c < 1 || r > 50 || c > 50) { cout << "ERROR: bad number\n"; break; }
            R = (int)r; C = (int)c;
            bool bad = false;
            for (int i = 0; i < R; i++) {
                char l2[101], ww[10][101];
                int k = 0;
                if (cin.getline(l2, 101)) k = splitWords(l2, ww);
                for (int j = 0; j < C; j++) {
                    long long v = (j < k) ? toNum(ww[j]) : -1;
                    if (v < 0) { bad = true; v = 0; }
                    h[i][j] = (int)v;
                    well[i][j] = rock[i][j] = false;
                    rain[i][j] = 0;
                }
            }
            if (bad) cout << "ERROR: bad number\n";
            else analyze(false, true);
            computeAll();
            break;
        }
        case 11: {
            if (cnt < 3) { cout << "ERROR: missing value\n"; break; }
            long long n = toNum(w[1]), m = toNum(w[2]);
            if (n < 2 || n > MX || m < 0 || m > 190) { cout << "ERROR: bad number\n"; break; }
            NR = (int)n; pm = (int)m;
            for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) A[i][j] = 0;
            bool bad = false;
            for (int e = 0; e < pm; e++) {
                char l2[101], ww[10][101];
                int k = 0;
                if (cin.getline(l2, 101)) { upper(l2); k = splitWords(l2, ww); }
                if (k < 2 || ww[0][0] < 'A' || ww[0][0] >= 'A' + NR || ww[1][0] < 'A' || ww[1][0] >= 'A' + NR) {
                    bad = true; pu[e] = pv[e] = 0; continue;
                }
                pu[e] = ww[0][0] - 'A'; pv[e] = ww[1][0] - 'A';
                A[pu[e]][pv[e]] = A[pv[e]][pu[e]] = 1;
            }
            if (bad) cout << "ERROR: bad number\n";
            else {
                long long byDet, dc2, g, byTry;
                countPlans(byDet, dc2, g, byTry);
                cout << "Plans by determinant: " << byDet << " (det calls " << dc2 << ")\n";
                cout << "Plans by trying groups: " << byTry << " (groups checked " << g << ")\n";
            }
            computeAll();
            break;
        }
        case 12:
            part0(true); part1(true); part2(true); part3(true);
            part4(true); part5(true); part6(true);
            printSigs();
            break;
        case 13: printSigs(); break;
        }
    }
    return 0;
}