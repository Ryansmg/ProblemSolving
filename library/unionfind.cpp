#include <vector>

struct UF {
    std::vector<int> p;
    UF(int n) : p(n + 1, -1) {}
    
    int find(int x) {
        return p[x] < 0 ? x : p[x] = find(p[x]);
    }

    bool merge(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) std::swap(a, b);
        p[a] += p[b]; p[b] = a;
        return true;
    }
};
