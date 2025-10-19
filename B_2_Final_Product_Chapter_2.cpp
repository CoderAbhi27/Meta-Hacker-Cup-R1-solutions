#include <bits/stdc++.h>
#include <sys/resource.h>

using namespace std;

#define fastIO                                                                 \
    ios::sync_with_stdio(false);                                               \
    cin.tie(NULL);                                                             \
    cout.tie(NULL);                                                            \
    cout.precision(numeric_limits<double>::max_digits10);
#define int long long

const int M = 1e9 + 7;

int powm(int x, int n) {
    x %= M;
    if (n == 0)
        return 1;
    else if (n == 1)
        return x;
    int p = powm(x * x, n / 2);
    if (n % 2)
        return p * x % M;
    else
        return p;
}

int mod_div(int p, int q) { return p % M * powm(q, M - 2) % M; }

int ncr(int n, int r) {
    if (r > n)
        return 0;
    int ans = 1;
    for (int i = 0; i < r; i++) {
        ans = ans * mod_div(n - i, i + 1) % M;
    }
    return ans;
}

void CoderAbhi27() {
    int n, a, b;
    cin >> n >> a >> b;

    vector<int> comb(60);
    for (int i = 0; i < 60; i++) {
        comb[i] = ncr(n + i - 1, i);
    } // 60*60

    set<int> p;
    int bb = b;
    for (int i = 2; i * i <= bb; i++) {
        while (bb % i == 0) {
            p.insert(i);
            bb /= i;
        }
    } // sqrt(B)
    if (bb > 1)
        p.insert(bb);

    auto func = [&](int x) {
        int ans = 1;
        for (auto i : p) {
            int c = 0;
            while (x % i == 0) {
                c++;
                x /= i;
            }
            ans = (ans * comb[c]) % M;
        } // logB
        return ans;
    }; // logB
    auto cnt = [&](int x, int y) {
        if (x > a)
            return 0LL;
        return func(x) * func(y) % M;
    }; // logB

    int ans = 0;
    for (int i = 1; i * i <= b; i++) {
        if (b % i == 0) {
            ans = (ans + cnt(i, b / i)) % M; // logB
            if (i != b / i)
                ans = (ans + cnt(b / i, i)) % M; // logB
        } // cbrt(b)*logB
    } // sqrt(B) + cbrt(B)*logB

    cout << ans << '\n';
}

// TC : O(sqrt(B) + cbrt(B)*log(B))
// SC : O(log(B))

void run_with_stack_size(size_t);

int32_t main() {
    run_with_stack_size(ULONG_MAX);
    fastIO;
#ifndef ONLINE_JUDGE
    freopen("final_product_chapter_2_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int t = 1;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        cout << "Case #" << i << ": ";
        CoderAbhi27();
    }
    return 0;
}

void run_with_stack_size(size_t s) {
    const rlim_t kStackSize = s;
    struct rlimit rl;
    int32_t result;

    result = getrlimit(RLIMIT_STACK, &rl);
    if (result == 0) {
        if (rl.rlim_cur < kStackSize) {
            rl.rlim_cur = kStackSize;
            result = setrlimit(RLIMIT_STACK, &rl);
        }
    }
}
