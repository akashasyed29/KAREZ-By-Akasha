#include <iostream>
#include <iomanip>

using namespace std;

const int MAX_N = 30;
const int MAX_M = 20;
const int MAX_R = 25;
const int MAX_C = 30;
const int MAX_NR = 12;
const int MAX_PIPES = 70;
const int MAX_BASINS = 55;
const long long MOD_SIG = 1000000007LL;
const long long MOD_WALK = 1000003LL;

int myAbs(int x);
void addSig(long long &S, long long x);
long long nextRandom(long long &state);
int rnd(long long &state, int lo, int hi);
void startPart(long long &state, long long ID, int p);
int strLen(const char s[]);
void strCopy(char dst[], const char src[]);
int strCmp(const char a[], const char b[]);
void toUpperStr(char s[]);
int splitWords(const char line[], char words[][105], int maxWords);
bool parseNumber(const char s[], long long &val);
long long computeParams(long long ID, int params[]);
void printPart0(long long ID, const int params[], long long p0Sig);
int typeRank(char c);
void buildPeople(long long ID, int N, char mType[], int mSize[], char mCode[][8], int mLR[], int mLC[], long long mDemand[], long long &totalD, long long &p1Sig);
void printPart1(int N, const char mType[], const int mSize[], const char mCode[][8], const int mLR[], const int mLC[], const long long mDemand[], long long totalD, long long p1Sig);
bool precedesPolicyA(int a, int b, const char mType[], const long long mDemand[], int VAR);
void runPolicyA(int N, long long V, int VAR, const char mType[], const long long mDemand[], int orderA[], long long allocA[]);
void runPolicyBSubset(int k, long long W, const long long d[], long long alloc[]);
void runPolicyC(int N, long long V, const char mType[], const long long mDemand[], long long allocC[]);
void computeMeasures(int N, const long long mDemand[], const long long alloc[], long long m[]);
void searchDemandCounts(int N, const long long sortedD[], long long X, int &ans, int &binCmp, int &linCmp);
long long runAndPrintPart2(int N, int PCT, int VAR, long long totalD, const char mType[], const long long mDemand[], bool doPrint);
void solveTankerRec(int idx, int count, int curL, int curP, int capQ, int version, const int s[], const int p[], const int sufP[], int curPick[], int bestPick[], int &bestP, int &bestL, long long &calls);
void runTankerVersion(int count, int capQ, int version, const int s[], const int p[], int bestPick[], int &bestP, int &bestL, long long &calls);
long long runAndPrintPart3(long long ID, int M, int Q, bool doPrint);
bool getNextDownhill(int r, int c, int R, int C, int DIR, const int h[][MAX_C], const int cellType[][MAX_C], int &nr, int &nc);
void findSinkRec(int r, int c, int R, int C, int DIR, const int h[][MAX_C], const int cellType[][MAX_C], bool useMemo, int memoR[][MAX_C], int memoC[][MAX_C], int &sr, int &sc, long long &calls);
void analyzeGrid(int R, int C, int DIR, const int h[][MAX_C], const int cellType[][MAX_C], const int rain[][MAX_C], char flowCh[][MAX_C], char basinCh[][MAX_C], int &numBasins, int bRow[], int bCol[], int bCells[], long long bWater[], long long &callsMemo, long long &callsNoMemo);
void printMapAnalysis(int R, int C, const int h[][MAX_C], const int cellType[][MAX_C], const char flowCh[][MAX_C], const char basinCh[][MAX_C], int numBasins, const int bRow[], const int bCol[], const int bCells[], const long long bWater[], long long callsMemo, long long callsNoMemo);
long long runAndPrintPart4(long long ID, int R, int C, int SM, int DIR, int KW, int KB, char basinCh[][MAX_C], int &numBasins, long long bWater[], bool doPrint);
void matMul(int n, const long long A[][MAX_NR], const long long B[][MAX_NR], long long C[][MAX_NR], long long &mults);
void matPowRec(int n, const long long A[][MAX_NR], int k, long long P[][MAX_NR], long long &mults);
long long detRec(const long long m[][MAX_NR], int s, long long &calls);
void visitNetworkRec(int u, int NR, int numPipes, const int selected[], const int pipeU[], const int pipeV[], bool visited[]);
void countPlansRec(int edgeIdx, int chosenCnt, int NR, int numPipes, const int pipeU[], const int pipeV[], int selected[], long long &checked, long long &plans);
void countSpanningPlans(int NR, const long long adj[][MAX_NR], int numPipes, const int pipeU[], const int pipeV[], long long &detPlans, long long &detCalls, long long &checked, long long &brutePlans);
void printPart5(int NR, int K, int numPipes, const int pipeU[], const int pipeV[], const long long A[][MAX_NR], const long long A2[][MAX_NR], const long long W2[][MAX_NR], long long m1, long long m2, long long detPlans, long long brutePlans, long long detCalls, long long checked, long long sig);
long long runAndPrintPart5(long long ID, int NR, int K, bool doPrint);
void buildSmsReport(long long ID, int R, int C, const char basinCh[][MAX_C], int &smsLen, int &smsNeeded, long long &smsHash, bool &roundOk, char smsText[]);
long long runAndPrintPart6(long long ID, int N, int R, int C, const char mCode[][8], const int mLR[], const int mLC[], const long long mDemand[], const char basinCh[][MAX_C], int numBasins, const long long bWater[], bool doPrint);
void handleFind(int N, const char mCode[][8], const char mType[], const int mSize[], const long long mDemand[], const int mLR[], const int mLC[], const char rawCode[]);
void handleTestMap(int r, int c, int DIR);
void handleTestPipes(int n, int m);
int getCommandId(const char cmd[]);
void runAllOrSign(long long ID, const int params[], const char mType[], const int mSize[], const char mCode[][8], const int mLR[], const int mLC[], const long long mDemand[], long long totalD, long long p0Sig, long long p1Sig, bool printAll);
void dispatchCommand(int cmdId, const char words[][105], int wCount, bool &hasId, long long &ID, int params[], char mType[], int mSize[], char mCode[][8], int mLR[], int mLC[], long long mDemand[], long long &totalD, long long &p0Sig, long long &p1Sig);

// Computes absolute value of an integer without cmath/cstdlib.
// Input: integer x. Output: non-negative absolute value of x.
int myAbs(int x) {
    return (x < 0) ? -x : x;
}

// Updates a rolling signature value S with a non-negative number x.
// Input: reference to signature S, value x. Output: updated S via reference.
void addSig(long long &S, long long x) {
    S = (S * 31 + x) % MOD_SIG;
}

// Advances the linear congruential random state and returns the next value.
// Input: reference to state. Output: next pseudo-random integer in [1, 2147483646].
long long nextRandom(long long &state) {
    state = (state * 48271LL) % 2147483647LL;
    return state;
}

// Generates a pseudo-random integer in the inclusive range [lo, hi].
// Input: reference to state, lower bound lo, upper bound hi. Output: random integer in [lo, hi].
int rnd(long long &state, int lo, int hi) {
    return lo + (int)(nextRandom(state) % (hi - lo + 1));
}

// Initializes the random state for part p using ID and runs 10 warm-up steps.
// Input: reference to state, 6-digit ID, part number p. Output: initialized state via reference.
void startPart(long long &state, long long ID, int p) {
    state = ID * 10LL + p;
    for (int i = 0; i < 10; i++) {
        nextRandom(state);
    }
}

// Returns the length of a null-terminated character array.
// Input: char array s. Output: number of characters before '\0'.
int strLen(const char s[]) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}

// Copies a null-terminated character array from src to dst.
// Input: destination dst, source src. Output: copied string in dst.
void strCopy(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// Compares two null-terminated strings lexicographically.
// Input: strings a and b. Output: 0 if equal, <0 if a<b, >0 if a>b.
int strCmp(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return (int)a[i] - (int)b[i];
        i++;
    }
    return (int)a[i] - (int)b[i];
}

// Converts all lowercase ASCII letters in s to uppercase in place.
// Input: char array s. Output: uppercase string in s.
void toUpperStr(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (char)(s[i] - 'a' + 'A');
        }
    }
}

// Splits a command line into whitespace-separated tokens (up to maxWords).
// Input: input line, 2D words array, maxWords. Output: count of words extracted.
int splitWords(const char line[], char words[][105], int maxWords) {
    int count = 0, i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') i++;
        if (line[i] == '\0') break;
        int j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            if (count < maxWords && j < 100) words[count][j++] = line[i];
            i++;
        }
        if (count < maxWords) words[count][j] = '\0';
        count++;
    }
    return (count > maxWords) ? maxWords : count;
}

// Parses a non-negative integer string (1 to 9 digits) into a long long.
// Input: token s, reference val. Output: true if valid number, false if bad number.
bool parseNumber(const char s[], long long &val) {
    int len = strLen(s);
    if (len == 0 || len > 9) return false;
    val = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        val = val * 10LL + (s[i] - '0');
    }
    return true;
}

// Computes the 13 personal parameters from the 6-digit ID and returns P0 signature.
// Input: ID, array params[13]. Output: fills params[0..12] and returns P0 signature.
long long computeParams(long long ID, int params[]) {
    params[0] = 12 + (int)(ID % 7);
    params[1] = 40 + (int)(ID % 31);
    params[2] = (int)(ID % 2);
    params[3] = 10 + (int)(ID % 6);
    params[4] = 12000 + 500 * (int)(ID % 13);
    params[5] = 12 + (int)(ID % 5);
    params[6] = 16 + (int)((ID / 10) % 7);
    params[7] = 5 + (int)((ID / 100) % 3);
    params[8] = (int)(ID % 8);
    params[9] = 2 + (int)((ID / 1000) % 3);
    params[10] = 3 + (int)((ID / 10000) % 4);
    params[11] = 6 + (int)((ID / 7) % 3);
    params[12] = 20 + (int)(ID % 11);
    long long sig = 0;
    for (int i = 0; i < 13; i++) addSig(sig, params[i]);
    return sig;
}

// Prints Part 0 parameters and P0 signature.
// Input: ID, params[13], P0 signature. Output: prints formatted Part 0 table.
void printPart0(long long ID, const int params[], long long p0Sig) {
    const char names[13][8] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
    cout << "--- PART 0: PERSONAL PARAMETERS (ID = " << setfill('0') << setw(6) << ID << setfill(' ') << ") ---\n";
    for (int i = 0; i < 13; i++) {
        cout << setw(4) << left << names[i] << " = " << params[i] << "\n";
    }
    cout << right << "P0 SIGNATURE = " << p0Sig << "\n";
}

// Helper to get type rank (H=1, S=2, R=3, F=4) from type character.
// Input: type character c. Output: integer rank 1..4.
int typeRank(char c) {
    if (c == 'H') return 1;
    if (c == 'S') return 2;
    if (c == 'R') return 3;
    return 4;
}

// Generates all N mohallas for Part 1 and computes total demand D and P1 signature.
// Input: ID, N, mohalla arrays, references totalD and p1Sig. Output: populates mohalla data.
void buildPeople(long long ID, int N, char mType[], int mSize[], char mCode[][8], int mLR[], int mLC[], long long mDemand[], long long &totalD, long long &p1Sig) {
    long long state = 0;
    startPart(state, ID, 1);
    totalD = 0;
    for (int i = 0; i < N; i++) {
        int t = rnd(state, 1, 100);
        int lo = 300, hi = 6000, rate = 75;
        if (t <= 8) { mType[i] = 'H'; lo = 50; hi = 400; rate = 120; }
        else if (t <= 20) { mType[i] = 'S'; lo = 200; hi = 1500; rate = 20; }
        else if (t <= 40) { mType[i] = 'F'; lo = 5; hi = 60; rate = 3000; }
        else { mType[i] = 'R'; }
        mSize[i] = rnd(state, lo, hi);
        bool dup = true;
        while (dup) {
            mCode[i][0] = (char)('A' + rnd(state, 0, 25));
            mCode[i][1] = (char)('A' + rnd(state, 0, 25));
            mCode[i][2] = '-';
            int num = rnd(state, 100, 999);
            mCode[i][3] = (char)('0' + (num / 100));
            mCode[i][4] = (char)('0' + ((num / 10) % 10));
            mCode[i][5] = (char)('0' + (num % 10));
            mCode[i][6] = '\0';
            dup = false;
            for (int k = 0; k < i; k++) {
                if (strCmp(mCode[i], mCode[k]) == 0) dup = true;
            }
        }
        mLR[i] = rnd(state, 0, 99);
        mLC[i] = rnd(state, 0, 99);
        mDemand[i] = (long long)mSize[i] * rate;
        totalD += mDemand[i];
    }
    p1Sig = 0;
    for (int i = 0; i < N; i++) {
        addSig(p1Sig, typeRank(mType[i]));
        addSig(p1Sig, mSize[i]);
        for (int c = 0; c < 6; c++) addSig(p1Sig, (int)mCode[i][c]);
        addSig(p1Sig, mLR[i]);
        addSig(p1Sig, mLC[i]);
        addSig(p1Sig, mDemand[i]);
    }
    addSig(p1Sig, totalD);
}

// Prints Part 1 mohalla table, type summaries, total demand D, and P1 signature.
// Input: N, mohalla arrays, totalD, p1Sig. Output: prints Part 1 output.
void printPart1(int N, const char mType[], const int mSize[], const char mCode[][8], const int mLR[], const int mLC[], const long long mDemand[], long long totalD, long long p1Sig) {
    cout << "--- PART 1: THE PEOPLE OF THE VALLEY ---\n";
    cout << "No  Code    Type  Size   Demand      Loc\n";
    for (int i = 0; i < N; i++) {
        cout << setw(2) << (i + 1) << "  " << mCode[i] << "  " << setw(4) << mType[i]
             << "  " << setw(5) << mSize[i] << "  " << setw(9) << mDemand[i]
             << "  (" << mLR[i] << "," << mLC[i] << ")\n";
    }
    const char types[4] = {'H', 'S', 'R', 'F'};
    for (int t = 0; t < 4; t++) {
        int cnt = 0;
        long long sum = 0;
        for (int i = 0; i < N; i++) {
            if (mType[i] == types[t]) { cnt++; sum += mDemand[i]; }
        }
        cout << "Type " << types[t] << ": count = " << cnt << ", total demand = " << sum << "\n";
    }
    cout << "Total Valley Demand D = " << totalD << "\n";
    cout << "P1 SIGNATURE = " << p1Sig << "\n";
}

// Compares two mohalla indices a and b according to Policy A priority rules.
// Input: indices a, b, mType, mDemand, VAR. Output: true if a should precede b.
bool precedesPolicyA(int a, int b, const char mType[], const long long mDemand[], int VAR) {
    int ra = typeRank(mType[a]), rb = typeRank(mType[b]);
    if (ra != rb) return ra < rb;
    if (mDemand[a] != mDemand[b]) {
        return (VAR == 0) ? (mDemand[a] < mDemand[b]) : (mDemand[a] > mDemand[b]);
    }
    return a < b;
}

// Computes Policy A allocation and stores the serving order indices in orderA.
// Input: N, V, VAR, mType, mDemand, orderA, allocA. Output: populates orderA and allocA.
void runPolicyA(int N, long long V, int VAR, const char mType[], const long long mDemand[], int orderA[], long long allocA[]) {
    for (int i = 0; i < N; i++) { orderA[i] = i; allocA[i] = 0; }
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++) {
            if (precedesPolicyA(orderA[j], orderA[best], mType, mDemand, VAR)) best = j;
        }
        int tmp = orderA[i]; orderA[i] = orderA[best]; orderA[best] = tmp;
    }
    long long remV = V;
    for (int i = 0; i < N; i++) {
        int idx = orderA[i];
        long long give = (remV >= mDemand[idx]) ? mDemand[idx] : remV;
        allocA[idx] = give;
        remV -= give;
    }
}

// Computes Policy B (largest remainder method) allocation for any subset of mohallas.
// Input: count k, water budget W, demands d[], output alloc[]. Output: populates alloc[0..k-1].
void runPolicyBSubset(int k, long long W, const long long d[], long long alloc[]) {
    long long rem[MAX_N], sumBase = 0, sumD = 0;
    int idx[MAX_N];
    for (int i = 0; i < k; i++) { sumD += d[i]; idx[i] = i; }
    if (k == 0 || sumD == 0) {
        for (int i = 0; i < k; i++) alloc[i] = 0;
        return;
    }
    for (int i = 0; i < k; i++) {
        alloc[i] = (W * d[i]) / sumD;
        rem[i] = (W * d[i]) % sumD;
        sumBase += alloc[i];
    }
    long long left = W - sumBase;
    for (int i = 0; i < k - 1; i++) {
        int best = i;
        for (int j = i + 1; j < k; j++) {
            if (rem[idx[j]] > rem[idx[best]] || (rem[idx[j]] == rem[idx[best]] && idx[j] < idx[best])) {
                best = j;
            }
        }
        int tmp = idx[i]; idx[i] = idx[best]; idx[best] = tmp;
    }
    for (int i = 0; i < left && i < k; i++) alloc[idx[i]] += 1;
}

// Computes Policy C: Hospital/School priority protection up to 80%, then proportional share.
// Input: N, V, mType, mDemand, allocC. Output: populates allocC[0..N-1] summing to V.
void runPolicyC(int N, long long V, const char mType[], const long long mDemand[], long long allocC[]) {
    long long remV = V, remD[MAX_N], extra[MAX_N];
    for (int i = 0; i < MAX_N; i++) { remD[i] = 0; extra[i] = 0; }
    for (int i = 0; i < N; i++) {
        allocC[i] = 0;
        if (mType[i] == 'H' || mType[i] == 'S') {
            long long target = (mDemand[i] * 80) / 100;
            long long give = (remV >= target) ? target : remV;
            allocC[i] = give;
            remV -= give;
        }
        remD[i] = mDemand[i] - allocC[i];
    }
    runPolicyBSubset(N, remV, remD, extra);
    for (int i = 0; i < N; i++) allocC[i] += extra[i];
}

// Computes the four fairness measures (FULL, ZERO, MIN%, AVG%) for a policy allocation.
// Input: N, mDemand, alloc, output array m[4]. Output: m[0]=FULL, m[1]=ZERO, m[2]=MIN%, m[3]=AVG%.
void computeMeasures(int N, const long long mDemand[], const long long alloc[], long long m[]) {
    m[0] = 0; m[1] = 0; m[2] = 100; m[3] = 0;
    long long sumPct = 0;
    for (int i = 0; i < N; i++) {
        if (alloc[i] == mDemand[i]) m[0]++;
        if (alloc[i] == 0) m[1]++;
        long long pct = (alloc[i] * 100) / mDemand[i];
        if (pct < m[2]) m[2] = pct;
        sumPct += pct;
    }
    m[3] = sumPct / N;
}

// Runs binary search and linear search for demands <= X and counts comparisons.
// Input: N, sortedD[], target X, references ans, binCmp, linCmp. Output: results via references.
void searchDemandCounts(int N, const long long sortedD[], long long X, int &ans, int &binCmp, int &linCmp) {
    int lo = 0, hi = N;
    binCmp = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        binCmp++;
        if (sortedD[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    ans = lo;
    int pos = 0;
    linCmp = 0;
    while (pos < N) {
        linCmp++;
        if (sortedD[pos] > X) break;
        pos++;
    }
}

// Runs and prints all of Part 2 (Policies A, B, C, measures, searches) and returns P2 signature.
// Input: N, PCT, VAR, totalD, mType, mDemand. Output: prints Part 2 and returns P2 signature.
long long runAndPrintPart2(int N, int PCT, int VAR, long long totalD, const char mType[], const long long mDemand[], bool doPrint) {
    long long V = (totalD * PCT) / 100;
    int orderA[MAX_N];
    long long allocA[MAX_N], allocB[MAX_N], allocC[MAX_N], measA[4], measB[4], measC[4], sortedD[MAX_N];
    runPolicyA(N, V, VAR, mType, mDemand, orderA, allocA);
    runPolicyBSubset(N, V, mDemand, allocB);
    runPolicyC(N, V, mType, mDemand, allocC);
    computeMeasures(N, mDemand, allocA, measA);
    computeMeasures(N, mDemand, allocB, measB);
    computeMeasures(N, mDemand, allocC, measC);
    for (int i = 0; i < N; i++) sortedD[i] = mDemand[i];
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (sortedD[j] > sortedD[j + 1]) { long long t = sortedD[j]; sortedD[j] = sortedD[j + 1]; sortedD[j + 1] = t; }
        }
    }
    long long xs[3] = {V / N, 50000LL, 250000LL}, sig = 0;
    addSig(sig, V);
    for (int i = 0; i < N; i++) addSig(sig, allocA[i]);
    for (int i = 0; i < N; i++) addSig(sig, allocB[i]);
    for (int i = 0; i < 4; i++) addSig(sig, measA[i]);
    for (int i = 0; i < 4; i++) addSig(sig, measB[i]);
    if (doPrint) {
        cout << "--- PART 2: SHARING THE WATER FAIRLY ---\nV = " << V << "\nPolicy A order:";
        for (int i = 0; i < N; i++) cout << " " << (orderA[i] + 1);
        cout << "\nNo     Demand    PolicyA    PolicyB    PolicyC\n";
        for (int i = 0; i < N; i++) cout << setw(2) << (i + 1) << "  " << setw(9) << mDemand[i] << "  " << setw(9) << allocA[i] << "  " << setw(9) << allocB[i] << "  " << setw(9) << allocC[i] << "\n";
        cout << "Policy A: FULL=" << measA[0] << " ZERO=" << measA[1] << " MIN%=" << measA[2] << " AVG%=" << measA[3] << "\n";
        cout << "Policy B: FULL=" << measB[0] << " ZERO=" << measB[1] << " MIN%=" << measB[2] << " AVG%=" << measB[3] << "\n";
        cout << "Policy C: FULL=" << measC[0] << " ZERO=" << measC[1] << " MIN%=" << measC[2] << " AVG%=" << measC[3] << "\n";
    }
    for (int k = 0; k < 3; k++) {
        int ans = 0, bCmp = 0, lCmp = 0;
        searchDemandCounts(N, sortedD, xs[k], ans, bCmp, lCmp);
        addSig(sig, xs[k]); addSig(sig, ans); addSig(sig, bCmp); addSig(sig, lCmp);
        if (doPrint) cout << "X" << (k + 1) << " = " << xs[k] << ": answer = " << ans << ", binary = " << bCmp << " comparisons, linear = " << lCmp << " comparisons\n";
    }
    if (doPrint) cout << "P2 SIGNATURE = " << sig << "\n";
    return sig;
}

// Recursive solver for Part 3 tanker loading (versions 1, 2, and 3).
// Input: idx, count, curL, curP, capQ, version, arrays s/p/sufP/curPick/bestPick, refs bestP/bestL/calls.
void solveTankerRec(int idx, int count, int curL, int curP, int capQ, int version,
                    const int s[], const int p[], const int sufP[], int curPick[], int bestPick[],
                    int &bestP, int &bestL, long long &calls) {
    calls++;
    if (version == 3 && (curP + sufP[idx] < bestP)) return;
    if (idx == count) {
        if (curL <= capQ && (curP > bestP || (curP == bestP && curL < bestL))) {
            bestP = curP; bestL = curL;
            for (int i = 0; i < count; i++) bestPick[i] = curPick[i];
        }
        return;
    }
    if (version == 1 || curL + s[idx] <= capQ) {
        curPick[idx] = 1;
        solveTankerRec(idx + 1, count, curL + s[idx], curP + p[idx], capQ, version, s, p, sufP, curPick, bestPick, bestP, bestL, calls);
    }
    curPick[idx] = 0;
    solveTankerRec(idx + 1, count, curL, curP, capQ, version, s, p, sufP, curPick, bestPick, bestP, bestL, calls);
}

// Runs a specific recursive version (1, 2, or 3) on count requests with capacity capQ.
// Input: count, capQ, version, s[], p[], bestPick[], refs bestP, bestL, calls. Output: optimal load & calls.
void runTankerVersion(int count, int capQ, int version, const int s[], const int p[],
                      int bestPick[], int &bestP, int &bestL, long long &calls) {
    int sufP[MAX_M + 1], curPick[MAX_M];
    sufP[count] = 0;
    for (int i = count - 1; i >= 0; i--) sufP[i] = sufP[i + 1] + p[i];
    for (int i = 0; i < count; i++) { curPick[i] = 0; bestPick[i] = 0; }
    bestP = 0; bestL = 0; calls = 0;
    solveTankerRec(0, count, 0, 0, capQ, version, s, p, sufP, curPick, bestPick, bestP, bestL, calls);
}

// Runs and prints Part 3 (Emergency Tanker) and returns P3 signature.
// Input: ID, M, Q, doPrint flag. Output: prints Part 3 if requested and returns P3 signature.
long long runAndPrintPart3(long long ID, int M, int Q, bool doPrint) {
    long long state = 0;
    startPart(state, ID, 3);
    int s[MAX_M], p[MAX_M], pick1[MAX_M], pick2[MAX_M], pick3[MAX_M], pickSmall[MAX_M];
    for (int j = 0; j < M; j++) {
        s[j] = rnd(state, 10, 90) * 100;
        p[j] = rnd(state, 1, 9);
    }
    int bP1, bL1, bP2, bL2, bP3, bL3, sP, sL;
    long long c1, c2, c3, cSmall;
    runTankerVersion(M, Q, 1, s, p, pick1, bP1, bL1, c1);
    runTankerVersion(M, Q, 2, s, p, pick2, bP2, bL2, c2);
    runTankerVersion(M, Q, 3, s, p, pick3, bP3, bL3, c3);
    int Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    runTankerVersion(4, Q4, 2, s, p, pickSmall, sP, sL, cSmall);
    long long sig = 0;
    for (int j = 0; j < M; j++) { addSig(sig, s[j]); addSig(sig, p[j]); }
    for (int j = 0; j < M; j++) if (pick3[j]) addSig(sig, j + 1);
    addSig(sig, bP3); addSig(sig, bL3); addSig(sig, c1); addSig(sig, c2); addSig(sig, c3); addSig(sig, Q4);
    for (int j = 0; j < 4; j++) if (pickSmall[j]) addSig(sig, j + 1);
    addSig(sig, sP); addSig(sig, sL); addSig(sig, cSmall);
    if (doPrint) {
        cout << "--- PART 3: THE EMERGENCY TANKER ---\n";
        for (int j = 0; j < M; j++) cout << "Request " << (j + 1) << ": " << s[j] << " litres, priority " << p[j] << "\n";
        cout << "Best group:";
        for (int j = 0; j < M; j++) if (pick3[j]) cout << " " << (j + 1);
        cout << " (" << bL3 << " litres, priority " << bP3 << ")\nCalls: Version 1 = " << c1 << ", Version 2 = " << c2 << ", Version 3 = " << c3 << "\n";
        cout << "SAME ANSWER IN ALL VERSIONS: " << ((bP1 == bP2 && bP2 == bP3 && bL1 == bL2 && bL2 == bL3) ? "YES" : "NO") << "\nSmall test: Q4 = " << Q4 << ", best group";
        for (int j = 0; j < 4; j++) if (pickSmall[j]) cout << " " << (j + 1);
        cout << " (" << sL << " litres, priority " << sP << "), " << cSmall << " calls\nP3 SIGNATURE = " << sig << "\n";
    }
    return sig;
}

// Finds the steepest downhill neighbour of cell (r, c) according to direction order DIR.
// Input: r, c, R, C, DIR, h[][], cellType[][], refs nr, nc. Output: true if flows downhill, false if sink.
bool getNextDownhill(int r, int c, int R, int C, int DIR, const int h[][MAX_C], const int cellType[][MAX_C], int &nr, int &nc) {
    if (cellType[r][c] == 1) return false;
    const int dirOrders[8][4] = {
        {0,1,2,3}, {1,2,3,0}, {2,3,0,1}, {3,0,1,2},
        {0,3,2,1}, {3,2,1,0}, {2,1,0,3}, {1,0,3,2}
    };
    const int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    int bestH = h[r][c];
    bool found = false;
    for (int d = 0; d < 4; d++) {
        int dir = dirOrders[DIR][d], tr = r + dr[dir], tc = c + dc[dir];
        if (tr >= 0 && tr < R && tc >= 0 && tc < C && cellType[tr][tc] != 2 && h[tr][tc] < bestH) {
            bestH = h[tr][tc]; nr = tr; nc = tc; found = true;
        }
    }
    return found;
}

// Recursive sink finder for Part 4 (useMemo = true uses memoR/memoC, false recomputes).
// Input: r, c, R, C, DIR, h, cellType, useMemo, memoR, memoC, refs sr, sc, calls. Output: sink (sr, sc).
void findSinkRec(int r, int c, int R, int C, int DIR, const int h[][MAX_C], const int cellType[][MAX_C],
                 bool useMemo, int memoR[][MAX_C], int memoC[][MAX_C], int &sr, int &sc, long long &calls) {
    calls++;
    if (useMemo && memoR[r][c] != -1) {
        sr = memoR[r][c]; sc = memoC[r][c];
        return;
    }
    int nr = -1, nc = -1;
    if (!getNextDownhill(r, c, R, C, DIR, h, cellType, nr, nc)) {
        sr = r; sc = c;
    } else {
        findSinkRec(nr, nc, R, C, DIR, h, cellType, useMemo, memoR, memoC, sr, sc, calls);
    }
    if (useMemo) { memoR[r][c] = sr; memoC[r][c] = sc; }
}

// Analyzes water flow, basins, rainfall, and call counts on an R x C grid.
// Input: grid dims, DIR, h, cellType, rain, output arrays & counts. Output: basin tables and call counts.
void analyzeGrid(int R, int C, int DIR, const int h[][MAX_C], const int cellType[][MAX_C], const int rain[][MAX_C],
                 char flowCh[][MAX_C], char basinCh[][MAX_C], int &numBasins, int bRow[], int bCol[],
                 int bCells[], long long bWater[], long long &callsMemo, long long &callsNoMemo) {
    int memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C], sinkR[MAX_R][MAX_C], sinkC[MAX_R][MAX_C];
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { memoR[i][j] = -1; memoC[i][j] = -1; }
    callsMemo = 0; callsNoMemo = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (cellType[i][j] == 2) { flowCh[i][j] = '#'; continue; }
            int sr1, sc1, sr2, sc2, nr, nc;
            findSinkRec(i, j, R, C, DIR, h, cellType, true, memoR, memoC, sr1, sc1, callsMemo);
            findSinkRec(i, j, R, C, DIR, h, cellType, false, memoR, memoC, sr2, sc2, callsNoMemo);
            sinkR[i][j] = sr1; sinkC[i][j] = sc1;
            if (cellType[i][j] == 1) flowCh[i][j] = 'W';
            else if (!getNextDownhill(i, j, R, C, DIR, h, cellType, nr, nc)) flowCh[i][j] = 'o';
            else if (nr < i) flowCh[i][j] = '^';
            else if (nc > j) flowCh[i][j] = '>';
            else if (nr > i) flowCh[i][j] = 'v';
            else flowCh[i][j] = '<';
        }
    }
    numBasins = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (cellType[i][j] != 2 && sinkR[i][j] == i && sinkC[i][j] == j) {
                bRow[numBasins] = i; bCol[numBasins] = j; bCells[numBasins] = 0; bWater[numBasins] = 0; numBasins++;
            }
        }
    }
    for (int i = 0; i < numBasins - 1; i++) {
        int best = i;
        for (int j = i + 1; j < numBasins; j++) {
            int ha = h[bRow[j]][bCol[j]], hb = h[bRow[best]][bCol[best]];
            if (ha < hb || (ha == hb && (bRow[j] < bRow[best] || (bRow[j] == bRow[best] && bCol[j] < bCol[best])))) best = j;
        }
        int tr = bRow[i]; bRow[i] = bRow[best]; bRow[best] = tr;
        int tc = bCol[i]; bCol[i] = bCol[best]; bCol[best] = tc;
    }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (cellType[i][j] == 2) { basinCh[i][j] = '#'; continue; }
            for (int b = 0; b < numBasins; b++) {
                if (sinkR[i][j] == bRow[b] && sinkC[i][j] == bCol[b]) {
                    basinCh[i][j] = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
                    bCells[b]++; bWater[b] += (long long)rain[i][j] * 200LL;
                }
            }
        }
    }
}

// Prints the flow map, basin map, basin table, and call counts for Part 4 or TESTMAP.
// Input: grid dims, h, cellType, flowCh, basinCh, basin arrays, call counts. Output: formatted maps & table.
void printMapAnalysis(int R, int C, const int h[][MAX_C], const int cellType[][MAX_C], const char flowCh[][MAX_C],
                      const char basinCh[][MAX_C], int numBasins, const int bRow[], const int bCol[],
                      const int bCells[], const long long bWater[], long long callsMemo, long long callsNoMemo) {
    cout << "Flow Map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << flowCh[i][j] << (j + 1 < C ? " " : "");
        cout << "\n";
    }
    cout << "Basin Map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << basinCh[i][j] << (j + 1 < C ? " " : "");
        cout << "\n";
    }
    cout << "Basin  Sink     Height  Type     Cells  Water(L)\n";
    for (int b = 0; b < numBasins; b++) {
        char ch = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
        int sr = bRow[b], sc = bCol[b];
        cout << "  " << ch << "    (" << setw(2) << sr << "," << setw(2) << sc << ")  "
             << setw(6) << h[sr][sc] << "  " << (cellType[sr][sc] == 1 ? "WELL   " : "NATURAL")
             << "  " << setw(5) << bCells[b] << "  " << setw(9) << bWater[b] << "\n";
    }
    cout << "Calls: " << callsMemo << " with memory, " << callsNoMemo << " without\n";
}

// Builds the Part 4 valley map, runs analysis, prints if requested, and returns P4 signature.
// Input: ID, R, C, SM, DIR, KW, KB, basinMap out, numBasins out, bWater out, doPrint. Output: P4 sig.
long long runAndPrintPart4(long long ID, int R, int C, int SM, int DIR, int KW, int KB,
                           char basinCh[][MAX_C], int &numBasins, long long bWater[], bool doPrint) {
    long long state = 0, callsMemo = 0, callsNoMemo = 0;
    startPart(state, ID, 4);
    int h[MAX_R][MAX_C], tmp[MAX_R][MAX_C], cellType[MAX_R][MAX_C], rain[MAX_R][MAX_C];
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { h[i][j] = rnd(state, 0, 499); cellType[i][j] = 0; rain[i][j] = 0; }
    const int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    for (int s = 0; s < SM; s++) {
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                int sum = h[i][j], cnt = 1;
                for (int d = 0; d < 4; d++) {
                    int nr = i + dr[d], nc = j + dc[d];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C) { sum += h[nr][nc]; cnt++; }
                }
                tmp[i][j] = sum / cnt;
            }
        }
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) h[i][j] = tmp[i][j];
    }
    int cr = rnd(state, 0, R - 1), cc = rnd(state, 0, C - 1);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
    for (int w = 0; w < KW; w++) { int r, c; do { r = rnd(state, 0, R - 1); c = rnd(state, 0, C - 1); } while (cellType[r][c] != 0); cellType[r][c] = 1; }
    for (int b = 0; b < KB; b++) { int r, c; do { r = rnd(state, 0, R - 1); c = rnd(state, 0, C - 1); } while (cellType[r][c] != 0); cellType[r][c] = 2; }
    int sr = rnd(state, 0, R - 1), sc = rnd(state, 0, C - 1), P = rnd(state, 60, 120);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { int val = P - 6 * (myAbs(i - sr) + myAbs(j - sc)); rain[i][j] = (val > 0 && cellType[i][j] != 2) ? val : 0; }
    char flowCh[MAX_R][MAX_C];
    int bRow[MAX_BASINS], bCol[MAX_BASINS], bCells[MAX_BASINS];
    analyzeGrid(R, C, DIR, h, cellType, rain, flowCh, basinCh, numBasins, bRow, bCol, bCells, bWater, callsMemo, callsNoMemo);
    long long sig = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(sig, h[i][j]);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(sig, (int)basinCh[i][j]);
    for (int b = 0; b < numBasins; b++) { addSig(sig, bRow[b]); addSig(sig, bCol[b]); addSig(sig, bCells[b]); addSig(sig, bWater[b]); }
    addSig(sig, callsMemo); addSig(sig, callsNoMemo);
    if (doPrint) {
        cout << "--- PART 4: MAP THE VALLEY ---\nHeight Map:\n";
        for (int i = 0; i < R; i++) { for (int j = 0; j < C; j++) cout << setw(4) << h[i][j] << (j + 1 < C ? " " : ""); cout << "\n"; }
        printMapAnalysis(R, C, h, cellType, flowCh, basinCh, numBasins, bRow, bCol, bCells, bWater, callsMemo, callsNoMemo);
        cout << "P4 SIGNATURE = " << sig << "\n";
    }
    return sig;
}

// Multiplies two n x n matrices modulo MOD_WALK and increments multiplication counter.
// Input: n, A, B, result C, reference mults. Output: C = (A * B) % MOD_WALK.
void matMul(int n, const long long A[][MAX_NR], const long long B[][MAX_NR], long long C[][MAX_NR], long long &mults) {
    mults++;
    long long temp[MAX_NR][MAX_NR];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long sum = 0;
            for (int k = 0; k < n; k++) sum = (sum + A[i][k] * B[k][j]) % MOD_WALK;
            temp[i][j] = sum;
        }
    }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) C[i][j] = temp[i][j];
}

// Recursively computes matrix power A^k modulo MOD_WALK and counts multiplications.
// Input: n, base matrix A, exponent k, result P, reference mults. Output: P = A^k.
void matPowRec(int n, const long long A[][MAX_NR], int k, long long P[][MAX_NR], long long &mults) {
    if (k == 1) {
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) P[i][j] = A[i][j] % MOD_WALK;
        return;
    }
    long long H[MAX_NR][MAX_NR];
    matPowRec(n, A, k / 2, H, mults);
    matMul(n, H, H, P, mults);
    if (k % 2 == 1) matMul(n, P, A, P, mults);
}

// Recursively computes the determinant of an s x s integer matrix along row 0.
// Input: matrix m, size s, reference calls. Output: determinant value.
long long detRec(const long long m[][MAX_NR], int s, long long &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0, sub[MAX_NR][MAX_NR];
    for (int col = 0; col < s; col++) {
        for (int r = 1; r < s; r++) {
            int sc = 0;
            for (int c = 0; c < s; c++) {
                if (c != col) sub[r - 1][sc++] = m[r][c];
            }
        }
        long long sign = (col % 2 == 0) ? 1LL : -1LL;
        total += sign * m[0][col] * detRec(sub, s - 1, calls);
    }
    return total;
}

// Recursive DFS helper to mark all reservoirs reachable from u using selected pipes.
// Input: current node u, NR, numPipes, selected[], pipeU[], pipeV[], visited[]. Output: updates visited[].
void visitNetworkRec(int u, int NR, int numPipes, const int selected[], const int pipeU[], const int pipeV[], bool visited[]) {
    visited[u] = true;
    for (int e = 0; e < numPipes; e++) {
        if (selected[e]) {
            int nxt = -1;
            if (pipeU[e] == u) nxt = pipeV[e];
            else if (pipeV[e] == u) nxt = pipeU[e];
            if (nxt != -1 && !visited[nxt]) visitNetworkRec(nxt, NR, numPipes, selected, pipeU, pipeV, visited);
        }
    }
}

// Recursive combination generator to count spanning trees (pipe plans) by brute force.
// Input: edgeIdx, chosenCnt, NR, numPipes, pipeU[], pipeV[], selected[], refs checked, plans.
void countPlansRec(int edgeIdx, int chosenCnt, int NR, int numPipes, const int pipeU[], const int pipeV[],
                   int selected[], long long &checked, long long &plans) {
    if (chosenCnt == NR - 1) {
        checked++;
        bool visited[MAX_NR];
        for (int i = 0; i < NR; i++) visited[i] = false;
        visitNetworkRec(0, NR, numPipes, selected, pipeU, pipeV, visited);
        bool allOk = true;
        for (int i = 0; i < NR; i++) if (!visited[i]) allOk = false;
        if (allOk) plans++;
        return;
    }
    if (edgeIdx == numPipes || (numPipes - edgeIdx) < (NR - 1 - chosenCnt)) return;
    selected[edgeIdx] = 1;
    countPlansRec(edgeIdx + 1, chosenCnt + 1, NR, numPipes, pipeU, pipeV, selected, checked, plans);
    selected[edgeIdx] = 0;
    countPlansRec(edgeIdx + 1, chosenCnt, NR, numPipes, pipeU, pipeV, selected, checked, plans);
}

// Computes spanning tree counts via Kirchhoff determinant and recursive subset enumeration.
// Input: NR, adj[][], numPipes, pipeU[], pipeV[], refs detPlans, detCalls, checked, brutePlans.
void countSpanningPlans(int NR, const long long adj[][MAX_NR], int numPipes, const int pipeU[], const int pipeV[],
                        long long &detPlans, long long &detCalls, long long &checked, long long &brutePlans) {
    long long L[MAX_NR][MAX_NR];
    for (int i = 0; i < NR; i++) {
        int deg = 0;
        for (int j = 0; j < NR; j++) {
            if (adj[i][j]) { deg++; L[i][j] = -1; }
            else L[i][j] = 0;
        }
        L[i][i] = deg;
    }
    detCalls = 0;
    detPlans = (NR <= 1) ? 1 : detRec(L, NR - 1, detCalls);
    int selected[MAX_PIPES];
    for (int i = 0; i < numPipes; i++) selected[i] = 0;
    checked = 0; brutePlans = 0;
    if (NR <= 1) { checked = 1; brutePlans = 1; }
    else countPlansRec(0, 0, NR, numPipes, pipeU, pipeV, selected, checked, brutePlans);
}

// Prints Part 5 reservoir network matrices, walk counts, plan counts, and P5 signature.
// Input: NR, K, pipe arrays, matrices A, A2, W2, counts, and signature. Output: formatted Part 5 output.
void printPart5(int NR, int K, int numPipes, const int pipeU[], const int pipeV[],
                const long long A[][MAX_NR], const long long A2[][MAX_NR], const long long W2[][MAX_NR],
                long long m1, long long m2, long long detPlans, long long brutePlans,
                long long detCalls, long long checked, long long sig) {
    cout << "--- PART 5: CONNECT THE RESERVOIRS ---\nPipes (" << numPipes << "):";
    for (int e = 0; e < numPipes; e++) cout << " " << (char)('A' + pipeU[e]) << (char)('A' + pipeV[e]);
    cout << "\nMatrix A:\n";
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) cout << A[i][j] << (j + 1 < NR ? " " : "");
        cout << "\n";
    }
    cout << "Diagonal of A^2:";
    for (int i = 0; i < NR; i++) cout << " " << A2[i][i];
    cout << "\nMatrix W = A^" << K << ":\n";
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) cout << setw(7) << W2[i][j] << (j + 1 < NR ? " " : "");
        cout << "\n";
    }
    cout << "Multiplications: " << m1 << " (Method 1) and " << m2 << " (Method 2)\n";
    cout << "Plans: " << detPlans << " (det) and " << brutePlans << " (Method 2), det calls = "
         << detCalls << ", groups checked = " << checked << "\nP5 SIGNATURE = " << sig << "\n";
}

// Builds Part 5 reservoir network, computes walks & spanning plans, and returns P5 signature.
// Input: ID, NR, K, doPrint flag. Output: prints Part 5 if requested and returns P5 signature.
long long runAndPrintPart5(long long ID, int NR, int K, bool doPrint) {
    long long state = 0;
    startPart(state, ID, 5);
    long long A[MAX_NR][MAX_NR], W1[MAX_NR][MAX_NR], W2[MAX_NR][MAX_NR], A2[MAX_NR][MAX_NR];
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) A[i][j] = 0;
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (rnd(state, 1, 100) <= 40) { A[u][v] = 1; A[v][u] = 1; }
        }
    }
    for (int v = 1; v < NR; v++) {
        bool hasPrev = false;
        for (int u = 0; u < v; u++) if (A[u][v]) hasPrev = true;
        if (!hasPrev) { A[v - 1][v] = 1; A[v][v - 1] = 1; }
    }
    int numPipes = 0, pipeU[MAX_PIPES], pipeV[MAX_PIPES];
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) if (A[u][v]) { pipeU[numPipes] = u; pipeV[numPipes] = v; numPipes++; }
    }
    long long m1 = 0, m2 = 0, mDummy = 0, detPlans = 0, detCalls = 0, checked = 0, brutePlans = 0, sig = 0;
    matMul(NR, A, A, A2, mDummy);
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) W1[i][j] = A[i][j];
    for (int step = 1; step < K; step++) matMul(NR, W1, A, W1, m1);
    matPowRec(NR, A, K, W2, m2);
    countSpanningPlans(NR, A, numPipes, pipeU, pipeV, detPlans, detCalls, checked, brutePlans);
    addSig(sig, NR); addSig(sig, numPipes);
    for (int e = 0; e < numPipes; e++) { addSig(sig, pipeU[e]); addSig(sig, pipeV[e]); }
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) addSig(sig, W2[i][j]);
    addSig(sig, m1); addSig(sig, m2); addSig(sig, detPlans); addSig(sig, detCalls); addSig(sig, checked); addSig(sig, brutePlans);
    if (doPrint) printPart5(NR, K, numPipes, pipeU, pipeV, A, A2, W2, m1, m2, detPlans, brutePlans, detCalls, checked, sig);
    return sig;
}

// Encodes the basin map into the SMS RLE format and verifies round-trip decoding.
// Input: ID, R, C, basinCh[][], refs smsLen, smsNeeded, smsHash, roundOk, out smsText[]. Output: SMS metrics.
void buildSmsReport(long long ID, int R, int C, const char basinCh[][MAX_C],
                    int &smsLen, int &smsNeeded, long long &smsHash, bool &roundOk, char smsText[]) {
    int pos = 0;
    const char prefix[6] = "KAREZ";
    for (int i = 0; i < 5; i++) smsText[pos++] = prefix[i];
    long long div = 100000;
    for (int d = 0; d < 6; d++) { smsText[pos++] = (char)('0' + ((ID / div) % 10)); div /= 10; }
    smsText[pos++] = ':';
    for (int r = 0; r < R; r++) {
        if (r > 0) smsText[pos++] = '/';
        int c = 0;
        while (c < C) {
            char ch = basinCh[r][c];
            int run = 1;
            while (c + run < C && basinCh[r][c + run] == ch) run++;
            if (run > 1) {
                if (run >= 10) smsText[pos++] = (char)('0' + (run / 10));
                smsText[pos++] = (char)('0' + (run % 10));
            }
            smsText[pos++] = ch;
            c += run;
        }
    }
    smsText[pos] = '\0'; smsLen = pos; smsNeeded = (smsLen + 159) / 160; smsHash = 0;
    for (int i = 0; i < smsLen; i++) smsHash = (smsHash * 131LL + (int)smsText[i]) % MOD_SIG;
    char dec[MAX_R][MAX_C];
    int p = 12, dr = 0, dc = 0;
    roundOk = true;
    while (p < smsLen) {
        if (smsText[p] == '/') { if (dc != C) roundOk = false; dr++; dc = 0; p++; continue; }
        int cnt = 0;
        while (p < smsLen && smsText[p] >= '0' && smsText[p] <= '9') { cnt = cnt * 10 + (smsText[p] - '0'); p++; }
        if (cnt == 0) cnt = 1;
        if (p >= smsLen) { roundOk = false; break; }
        char ch = smsText[p++];
        for (int k = 0; k < cnt; k++) { if (dr < R && dc < C) dec[dr][dc] = ch; dc++; }
    }
    if (dr != R - 1 || dc != C) roundOk = false;
    for (int i = 0; i < R && roundOk; i++) for (int j = 0; j < C; j++) if (dec[i][j] != basinCh[i][j]) roundOk = false;
}

// Runs and prints Part 6 (SMS Report & Basin Supply) and returns P6 signature.
// Input: ID, N, R, C, mohalla arrays, basinCh, numBasins, bWater, doPrint. Output: P6 signature.
long long runAndPrintPart6(long long ID, int N, int R, int C, const char mCode[][8], const int mLR[], const int mLC[],
                           const long long mDemand[], const char basinCh[][MAX_C], int numBasins, const long long bWater[], bool doPrint) {
    int smsLen = 0, smsNeeded = 0, cutOff = 0;
    long long smsHash = 0, mGot[MAX_N], remWater[MAX_BASINS], delivered = 0, waterLeft = 0, sig = 0;
    bool roundOk = false;
    char smsText[1200], mBasin[MAX_N];
    buildSmsReport(ID, R, C, basinCh, smsLen, smsNeeded, smsHash, roundOk, smsText);
    for (int b = 0; b < numBasins; b++) remWater[b] = bWater[b];
    for (int i = 0; i < N; i++) {
        mBasin[i] = basinCh[(mLR[i] * R) / 100][(mLC[i] * C) / 100]; mGot[i] = 0;
        if (mBasin[i] == '#') cutOff++;
    }
    for (int b = 0; b < numBasins; b++) {
        char bName = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
        int idxList[MAX_N], cnt = 0;
        long long subD[MAX_N], subAlloc[MAX_N], sumD = 0;
        for (int i = 0; i < N; i++) if (mBasin[i] == bName) { idxList[cnt] = i; subD[cnt] = mDemand[i]; sumD += mDemand[i]; cnt++; }
        if (cnt == 0) continue;
        if (sumD <= remWater[b]) { for (int k = 0; k < cnt; k++) mGot[idxList[k]] = subD[k]; remWater[b] -= sumD; }
        else { runPolicyBSubset(cnt, remWater[b], subD, subAlloc); for (int k = 0; k < cnt; k++) mGot[idxList[k]] = subAlloc[k]; remWater[b] = 0; }
    }
    for (int i = 0; i < N; i++) delivered += mGot[i];
    for (int b = 0; b < numBasins; b++) waterLeft += remWater[b];
    addSig(sig, smsLen); addSig(sig, smsNeeded); addSig(sig, smsHash);
    for (int i = 0; i < N; i++) { addSig(sig, (int)mBasin[i]); addSig(sig, mGot[i]); }
    addSig(sig, delivered); addSig(sig, waterLeft);
    if (doPrint) {
        cout << "--- PART 6: THE CONTROL ROOM ---\nSMS Report: " << smsText << "\nLength " << smsLen << ", SMS needed " << smsNeeded
             << ", hash " << smsHash << ", ROUND TRIP: " << (roundOk ? "OK" : "FAILED") << "\nNo  Code    Basin  Demand     Received   Pct\n";
        for (int i = 0; i < N; i++) cout << setw(2) << (i + 1) << "  " << mCode[i] << "    " << mBasin[i] << "    " << setw(9) << mDemand[i] << "  " << setw(9) << mGot[i] << "  " << setw(3) << ((mGot[i] * 100) / mDemand[i]) << "%\n";
        cout << "Delivered " << delivered << " litres, cut off " << cutOff << ", water left " << waterLeft << " litres\nP6 SIGNATURE = " << sig << "\n";
    }
    return sig;
}

// Handles the FIND <code> command using linear scan and comparison count.
// Input: N, mCode[][], mType[], mSize[], mDemand[], mLR[], mLC[], query code[]. Output: prints match or not found.
void handleFind(int N, const char mCode[][8], const char mType[], const int mSize[],
                const long long mDemand[], const int mLR[], const int mLC[], const char rawCode[]) {
    char target[105];
    strCopy(target, rawCode);
    toUpperStr(target);
    int cmp = 0;
    for (int i = 0; i < N; i++) {
        cmp++;
        if (strCmp(mCode[i], target) == 0) {
            cout << "Found mohalla " << (i + 1) << " (" << mCode[i] << "): type " << mType[i]
                 << ", size " << mSize[i] << ", demand " << mDemand[i]
                 << ", loc (" << mLR[i] << "," << mLC[i] << ") in " << cmp << " comparisons\n";
            return;
        }
    }
    cout << "Mohalla " << target << " not found after " << cmp << " comparisons\n";
}

// Handles the TESTMAP r c command by reading r rows of c heights and running Part 4 flow analysis.
// Input: r, c, DIR. Output: reads r x c grid from cin and prints flow/basin maps and call counts.
void handleTestMap(int r, int c, int DIR) {
    int h[MAX_R][MAX_C], cellType[MAX_R][MAX_C], rain[MAX_R][MAX_C];
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) { cin >> h[i][j]; cellType[i][j] = 0; rain[i][j] = 0; }
    }
    char dummyLine[105];
    cin.getline(dummyLine, 101);
    char flowCh[MAX_R][MAX_C], basinCh[MAX_R][MAX_C];
    int numBasins = 0, bRow[MAX_BASINS], bCol[MAX_BASINS], bCells[MAX_BASINS];
    long long bWater[MAX_BASINS], cMemo = 0, cNoMemo = 0;
    analyzeGrid(r, c, DIR, h, cellType, rain, flowCh, basinCh, numBasins, bRow, bCol, bCells, bWater, cMemo, cNoMemo);
    printMapAnalysis(r, c, h, cellType, flowCh, basinCh, numBasins, bRow, bCol, bCells, bWater, cMemo, cNoMemo);
}

// Handles the TESTPIPES n m command by reading m edges and running both spanning tree counters.
// Input: n reservoirs, m edges. Output: reads m edges from cin and prints plan counts.
void handleTestPipes(int n, int m) {
    long long adj[MAX_NR][MAX_NR];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) adj[i][j] = 0;
    for (int e = 0; e < m; e++) {
        char uStr[16], vStr[16];
        cin >> uStr >> vStr;
        toUpperStr(uStr); toUpperStr(vStr);
        int u = uStr[0] - 'A', v = vStr[0] - 'A';
        if (u >= 0 && u < n && v >= 0 && v < n && u != v) { adj[u][v] = 1; adj[v][u] = 1; }
    }
    char dummyLine[105];
    cin.getline(dummyLine, 101);
    int numPipes = 0, pipeU[MAX_PIPES], pipeV[MAX_PIPES];
    for (int u = 0; u < n; u++) {
        for (int v = u + 1; v < n; v++) {
            if (adj[u][v]) { pipeU[numPipes] = u; pipeV[numPipes] = v; numPipes++; }
        }
    }
    long long detPlans = 0, detCalls = 0, checked = 0, brutePlans = 0;
    countSpanningPlans(n, adj, numPipes, pipeU, pipeV, detPlans, detCalls, checked, brutePlans);
    cout << "TESTPIPES (" << n << " reservoirs, " << numPipes << " pipes): Plans = "
         << detPlans << " (det) and " << brutePlans << " (Method 2), det calls = "
         << detCalls << ", groups checked = " << checked << "\n";
}

// Maps an uppercase command word to an integer ID for the control room switch.
// Input: uppercase command token cmd. Output: integer command code (0 if unknown).
int getCommandId(const char cmd[]) {
    if (strCmp(cmd, "ID") == 0) return 1;
    if (strCmp(cmd, "PARAMS") == 0) return 2;
    if (strCmp(cmd, "PEOPLE") == 0) return 3;
    if (strCmp(cmd, "SHARE") == 0) return 4;
    if (strCmp(cmd, "TANKER") == 0) return 5;
    if (strCmp(cmd, "MAP") == 0) return 6;
    if (strCmp(cmd, "PIPES") == 0) return 7;
    if (strCmp(cmd, "REPORT") == 0) return 8;
    if (strCmp(cmd, "FIND") == 0) return 9;
    if (strCmp(cmd, "TESTMAP") == 0) return 10;
    if (strCmp(cmd, "TESTPIPES") == 0) return 11;
    if (strCmp(cmd, "ALL") == 0) return 12;
    if (strCmp(cmd, "SIGN") == 0) return 13;
    if (strCmp(cmd, "HELP") == 0) return 14;
    if (strCmp(cmd, "QUIT") == 0) return 15;
    return 0;
}

// Runs ALL or SIGN command across Parts 0..6 and computes FINAL signature.
// Input: ID, params, mohalla arrays, totalD, p0Sig, p1Sig, printAll flag. Output: prints parts/signatures.
void runAllOrSign(long long ID, const int params[], const char mType[], const int mSize[], const char mCode[][8],
                  const int mLR[], const int mLC[], const long long mDemand[], long long totalD,
                  long long p0Sig, long long p1Sig, bool printAll) {
    char basinCh[MAX_R][MAX_C];
    int numBasins = 0;
    long long bWater[MAX_BASINS];
    if (printAll) { printPart0(ID, params, p0Sig); printPart1(params[0], mType, mSize, mCode, mLR, mLC, mDemand, totalD, p1Sig); }
    long long p2 = runAndPrintPart2(params[0], params[1], params[2], totalD, mType, mDemand, printAll);
    long long p3 = runAndPrintPart3(ID, params[3], params[4], printAll);
    long long p4 = runAndPrintPart4(ID, params[5], params[6], params[7], params[8], params[9], params[10], basinCh, numBasins, bWater, printAll);
    long long p5 = runAndPrintPart5(ID, params[11], params[12], printAll);
    long long p6 = runAndPrintPart6(ID, params[0], params[5], params[6], mCode, mLR, mLC, mDemand, basinCh, numBasins, bWater, printAll);
    long long sigs[7] = {p0Sig, p1Sig, p2, p3, p4, p5, p6}, fin = 0;
    for (int i = 0; i < 7; i++) addSig(fin, sigs[i]);
    for (int i = 0; i < 7; i++) cout << "P" << i << " SIGNATURE = " << sigs[i] << "\n";
    cout << "FINAL = " << fin << "\n";
}

// Dispatches a single validated command in the control room.
// Input: cmdId, words, wCount, state variables by reference. Output: executes command or prints error.
void dispatchCommand(int cmdId, const char words[][105], int wCount, bool &hasId, long long &ID,
                     int params[], char mType[], int mSize[], char mCode[][8], int mLR[], int mLC[],
                     long long mDemand[], long long &totalD, long long &p0Sig, long long &p1Sig) {
    char basinCh[MAX_R][MAX_C];
    int numBasins = 0;
    long long bWater[MAX_BASINS], v1 = 0, v2 = 0;
    switch (cmdId) {
        case 1:
            if (wCount < 2) { cout << "ERROR: missing value\n"; return; }
            if (!parseNumber(words[1], v1)) { cout << "ERROR: bad number\n"; return; }
            if (v1 > 999999LL) { cout << "ERROR: ID must be from 0 to 999999\n"; return; }
            ID = v1; hasId = true; p0Sig = computeParams(ID, params);
            buildPeople(ID, params[0], mType, mSize, mCode, mLR, mLC, mDemand, totalD, p1Sig);
            printPart0(ID, params, p0Sig); break;
        case 2: printPart0(ID, params, p0Sig); break;
        case 3: printPart1(params[0], mType, mSize, mCode, mLR, mLC, mDemand, totalD, p1Sig); break;
        case 4: runAndPrintPart2(params[0], params[1], params[2], totalD, mType, mDemand, true); break;
        case 5: runAndPrintPart3(ID, params[3], params[4], true); break;
        case 6: runAndPrintPart4(ID, params[5], params[6], params[7], params[8], params[9], params[10], basinCh, numBasins, bWater, true); break;
        case 7: runAndPrintPart5(ID, params[11], params[12], true); break;
        case 8:
            runAndPrintPart4(ID, params[5], params[6], params[7], params[8], params[9], params[10], basinCh, numBasins, bWater, false);
            runAndPrintPart6(ID, params[0], params[5], params[6], mCode, mLR, mLC, mDemand, basinCh, numBasins, bWater, true); break;
        case 9:
            if (wCount < 2) { cout << "ERROR: missing value\n"; return; }
            handleFind(params[0], mCode, mType, mSize, mDemand, mLR, mLC, words[1]); break;
        case 10:
            if (wCount < 3) { cout << "ERROR: missing value\n"; return; }
            if (!parseNumber(words[1], v1) || !parseNumber(words[2], v2)) { cout << "ERROR: bad number\n"; return; }
            handleTestMap((int)v1, (int)v2, params[8]); break;
        case 11:
            if (wCount < 3) { cout << "ERROR: missing value\n"; return; }
            if (!parseNumber(words[1], v1) || !parseNumber(words[2], v2)) { cout << "ERROR: bad number\n"; return; }
            handleTestPipes((int)v1, (int)v2); break;
        case 12: runAllOrSign(ID, params, mType, mSize, mCode, mLR, mLC, mDemand, totalD, p0Sig, p1Sig, true); break;
        case 13: runAllOrSign(ID, params, mType, mSize, mCode, mLR, mLC, mDemand, totalD, p0Sig, p1Sig, false); break;
        case 14: cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code, TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT\n"; break;
    }
}

// Main control room command loop.
// Input: commands from standard input. Output: program banner and command responses.
int main() {
    cout << "KAREZ-26 by AKASHA SYED, CMS ID - 620228\n";
    char line[105], words[10][105], mType[MAX_N], mCode[MAX_N][8];
    int params[13], mSize[MAX_N], mLR[MAX_N], mLC[MAX_N];
    long long mDemand[MAX_N], ID = 0, totalD = 0, p0Sig = 0, p1Sig = 0;
    bool hasId = false;
    while (cin.getline(line, 101)) {
        cout << ">> " << line << "\n";
        int wCount = splitWords(line, words, 10);
        if (wCount == 0) continue;
        toUpperStr(words[0]);
        int cmdId = getCommandId(words[0]);
        if (cmdId == 0) { cout << "ERROR: unknown command\n"; continue; }
        if (cmdId == 15) break;
        if (!hasId && cmdId != 1 && cmdId != 14) { cout << "ERROR: give ID first\n"; continue; }
        dispatchCommand(cmdId, words, wCount, hasId, ID, params, mType, mSize, mCode, mLR, mLC, mDemand, totalD, p0Sig, p1Sig);
    }
    return 0;
}

