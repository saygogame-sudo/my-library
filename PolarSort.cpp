#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;
using ll = long long;
using uns= unsigned long long;
#define judge(a) if(a){cout<<"Yes"<<endl;}else{cout<<"No"<<endl;}
#define rep(i,a,b) for(ll i = (a); i < (b); i++)
#define all(v) v.begin(), v.end()

using P = pair<int, int>;

ll cross(P a, P b) {
    return (ll)a.first * b.second - (ll)a.second * b.first;
}

// 上半平面（x軸正方向を含む）なら0、下半平面なら1
int polarHalf(P a) {
    return (a.second < 0 || (a.second == 0 && a.first < 0));
}

// 偏角の大小比較
bool polarCmp(P a, P b) {
    int ha = polarHalf(a);
    int hb = polarHalf(b);

    if (ha != hb) return ha < hb;
    return cross(a, b) > 0;
}

// 偏角ソート
void polarSort(vector<P>& p) {
    sort(p.begin(), p.end(), polarCmp);
}

int polarLowerBound(const vector<P>& p, P q) {
    return lower_bound(p.begin(), p.end(), q, polarCmp)
           - p.begin();
}

int polarUpperBound(const vector<P>& p, P q) {
    return upper_bound(p.begin(), p.end(), q,
        [](P a, P b) {
            return polarCmp(a, b);
        }) - p.begin();
}

/*
使用例
偏角ソート[0,2π)
using P = pair<int, int>;
vector<P> p = {
    {1, 0},
    {1, 1},
    {0, 1},
    {-1, 0},
    {0, -1}
};　{0,0}はNG

polarSort(p);

P q = {1, 1};

int l = polarLowerBound(p, q); q未満の個数
int r = polarUpperBound(p, q); q以下の個数

cout << l << " " << r << endl;
*/