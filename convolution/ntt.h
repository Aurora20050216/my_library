template <int mod>
struct NumberTheoreticTransform {
    int root;
    NumberTheoreticTransform() {
        int g = 2;
        while (mod_pow(g, (mod - 1) / 2) == 1) g++;
        root = g;
    }
    int mod_pow(long long x, int n) {
        long long r = 1;
        for (; n; n >>= 1, x = x * x % mod) if (n & 1) r = r * x % mod;
        return r;
    }
    void ntt(vector<int>& a) {
        int n = a.size();
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            if (i < (j ^= bit)) swap(a[i], a[j]);
        }
        for (int k = 1; k < n; k <<= 1) {
            long long dw = mod_pow(root, (mod - 1) / (2 * k));
            for (int i = 0; i < n; i += 2 * k) {
                long long w = 1;
                for (int j = 0; j < k; j++, w = w * dw % mod) {
                    int u = a[i + j], v = a[i + j + k] * w % mod;
                    a[i + j] = u + v < mod ? u + v : u + v - mod;
                    a[i + j + k] = u - v < 0 ? u - v + mod : u - v;
                }
            }
        }
    }
    vector<int> multiply(vector<int> a, vector<int> b) {
        int need = a.size() + b.size() - 1, sz = 1;
        while (sz < need) sz <<= 1;
        a.resize(sz); b.resize(sz);
        ntt(a); ntt(b);
        long long inv = mod_pow(sz, mod - 2);
        for (int i = 0; i < sz; i++) a[i] = a[i] * inv % mod * b[i] % mod;
        reverse(a.begin() + 1, a.end());
        ntt(a);
        a.resize(need);
        return a;
    }
};

// NumberTheoreticTransform<998244353> ntt;
// auto C = ntt.multiply(A, B);