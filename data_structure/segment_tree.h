template <typename X>
struct SegTree {
    using FX = function<X(X, X)>;
    int n;
    FX fx;
    X ex;
    vector<X> dat;
    SegTree(int n, FX fx, X ex) : n(n), fx(fx), ex(ex), dat(2 * n, ex) {}
    void set(int i, X x) { dat[i + n] = x; }
    void build() {
        for (int i = n - 1; i > 0; --i) dat[i] = fx(dat[i << 1], dat[i << 1 | 1]);
    }
    void update(int i, X x) {
        for (dat[i += n] = x; i >>= 1; ) dat[i] = fx(dat[i << 1], dat[i << 1 | 1]);
    }
    X query(int l, int r) {
        X vl = ex, vr = ex;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) vl = fx(vl, dat[l++]);
            if (r & 1) vr = fx(dat[--r], vr);
        }
        return fx(vl, vr);
    }
};

/*
セグメントツリー
fx xのsegment同士の結合の関数
ex fxの単位元

RMQだったらこうする
auto fx = [](int x1, int x2) -> int { return min(x1, x2); };
int ex = numeric_limits<int>::max();
SegTree<int> rmq(n, fx, ex);
*/