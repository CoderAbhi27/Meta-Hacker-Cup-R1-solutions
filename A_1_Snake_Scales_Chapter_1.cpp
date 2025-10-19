#include <bits/stdc++.h>
#include <sys/resource.h>

using namespace std;

#define fastIO                                                                 \
    ios::sync_with_stdio(false);                                               \
    cin.tie(NULL);                                                             \
    cout.tie(NULL);                                                            \
    cout.precision(numeric_limits<double>::max_digits10);

void CoderAbhi27() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int mx = 0;
    for (int i = 0; i < n - 1; i++) {
        mx = max(mx, abs(a[i + 1] - a[i]));
    }
    cout << mx << '\n';
}

void run_with_stack_size(size_t);

int32_t main() {
    run_with_stack_size(ULONG_MAX);
    fastIO;
#ifndef ONLINE_JUDGE
    freopen("snake_scales_chapter_1_input.txt", "r", stdin);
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
