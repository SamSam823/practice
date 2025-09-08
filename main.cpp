#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;


long long modpow(long long a, long long e) {
    long long res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int,int>> queries(n);
    int maxA = 0;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        queries[i] = {a, b};
        maxA = max(maxA, a);
    }


    vector<long long> fact(maxA + 1), invfact(maxA + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxA; i++)
        fact[i] = (fact[i-1] * i) % MOD;

    invfact[maxA] = modpow(fact[maxA], MOD-2); 
    for (int i = maxA - 1; i >= 0; i--)
        invfact[i] = (invfact[i+1] * (i+1)) % MOD;

    
    for (auto [a, b] : queries) {
        if (b < 0 || b > a) {
            cout << 0 << "\n"; 
        } else {
            long long res = fact[a];
            res = (res * invfact[b]) % MOD;
            res = (res * invfact[a-b]) % MOD;
            cout << res << "\n";
        }
    }

    return 0;
}
