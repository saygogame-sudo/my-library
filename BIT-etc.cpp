#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using uns= unsigned long long;
#define judge(a) if(a){cout<<"Yes"<<endl;}else{cout<<"No"<<endl;}
#define rep(i,a,b) for(ll i = (a); i < (b); i++)

template <class T>
struct CoordinateCompression {
    vector<T> xs;

    CoordinateCompression() {}

    CoordinateCompression(vector<T> v) {
        xs = v;
        build();
    }

    void add(T x) {
        xs.push_back(x);
    }

    void build() {
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
    }

    // 元の値を圧縮後の座標に変換（0-indexed）
    int get(T x) const {
        return lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    }

    // 圧縮後の座標から元の値を取得
    T operator[](int i) const {
        return xs[i];
    }

    int size() const {
        return xs.size();
    }
};

/*
座標圧縮

使用例
vector<int> A = {100, 500, 100, 300, 1000};

CoordinateCompression<int> cc(A);

for (int x : A) {
    cout << cc.get(x) << " ";
}
    0 2 0 1 3
*/

struct BIT {
    int n;
    vector<ll> bit;

    BIT(int n) : n(n), bit(n + 1, 0) {}

    // a[i] に x を加算
    void add(int i, ll x) {
        i++; // 1-indexed に変換

        while (i <= n) {
            bit[i] += x;
            i += i & -i;
        }
    }

    // 区間 [0, r) の総和
    ll sum(int r) {
        ll res = 0;

        while (r > 0) {
            res += bit[r];
            r -= r & -r;
        }

        return res;
    }

    // 区間 [l, r) の総和
    ll sum(int l, int r) {
        return sum(r) - sum(l);
    }

    // a[i] の値を取得
    ll get(int i) {
        return sum(i, i + 1);
    }
};
/*
Fenwick Tree
使用例
BIT bit(5);

bit.add(0, 3);
bit.add(2, 5);
bit.add(3, 2);

cout << bit.sum(3) << endl;    // 8
cout << bit.sum(1, 4) << endl; // 7
cout << bit.get(2) << endl;    // 5    
*/




ll count_pairs(vector<ll> A, ll k) {
    int N = A.size();

    CoordinateCompression<ll> cc(A);
    BIT bit(cc.size());

    ll ans = 0;

    for (int j = 0; j < N; j++) {
        // A[j] - A[i] < k
        // A[i] > A[j] - k

        ll lower = A[j] - k;

        int x = upper_bound(// =kを含むならlower_bound
            cc.xs.begin(), cc.xs.end(), lower
        ) - cc.xs.begin();

        // A[i] > A[j] - k の個数
        ans += j - bit.sum(x);

        bit.add(cc.get(A[j]), 1);
    }

    return ans;
}

/*
A[i]-A[j]<kとなる組の個数
k=0のとき　転倒数

使用例

vector<ll> S(N + 1, 0);

for (int i = 0; i < N; i++) {
    S[i + 1] = S[i] + A[i];
}

ll ans = count_pairs(S, k);
（総和がk未満の部分列の個数）
*/

