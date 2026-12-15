#include <vector>


class segtree {
public:
    using T = long long;
    int n;
private:
    std::vector<T> data;

    inline T merge(const T& l, const T& r) {
        return l + r;
    }
    
    void update(int p, int s, int e, int pos, const T& val) {
        if(s == e) { data[p] = val; return; }
        if(pos <= (s + e) / 2) update(p*2, s, (s+e)/2, pos, val);
        else update(p*2+1, (s+e)/2+1, e, pos, val);
        data[p] = merge(data[p*2], data[p*2+1]);
    }

    T query(int p, int s, int e, int l, int r) {
        if(r<s || e<l) return {};
        if(s<=l && r<=e) return data[p];
        return merge(
            query(p*2, s, (s+e)/2, l, r),
            query(p*2+1, (s+e)/2+1, e, l, r)
        );
    }

    T build(int p, int s, int e, const std::vector<T>& arr) {
        if(s == e) return data[p] = arr[s-1];
        else return data[p] = merge(
            build(p*2, s, (s+e)/2, arr),
            build(p*2+1, (s+e)/2+1, e, arr)
        );
    }
public:
    segtree() = default;
    segtree(int len) : n(len) {
        data.resize(4 * len, T{});
    }
    segtree(const std::vector<T>& arr) : n(static_cast<int>(arr.size())) {
        build(1, 1, n, arr);
    }
};