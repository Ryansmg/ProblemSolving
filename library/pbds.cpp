#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template <typename T> using ordered_set_ = __gnu_pbds::tree<T, __gnu_pbds::null_type, std::less<>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
template <typename T> using ordered_multiset_ = __gnu_pbds::tree<T, __gnu_pbds::null_type, std::less_equal<>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
template <typename T> bool contains(ordered_set_<T> &oset_, T val_) {
    if(oset_.empty()) { return false; } return *oset_.find_by_order(oset_.order_of_key(val_)) == val_;
}
template <typename T> bool contains(ordered_multiset_<T> &omset_, T val_) { if(omset_.empty()) { return false; } return *omset_.find_by_order(omset_.order_of_key(val_)) == val_; }
template <typename T> void erase_one(ordered_multiset_<T> &omset_, T val_) { int index = omset_.order_of_key(val_); auto it = omset_.find_by_order(index); if(*it == val_) omset_.erase(it); }
template <typename T> void erase_all(ordered_multiset_<T> &omset_, T val_) { while(contains(omset_, val_)) erase_one(omset_, val_); }



/// 0-based
template <typename T>
class ordered_set : public __gnu_pbds::tree<T, __gnu_pbds::null_type, std::less<>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update> {
    const T& operator[](long long idx) {
        return *this->find_by_order(idx);
    }

    bool contains(const T& val) {
        if(this->empty()) return false;
        return this->find(val) != this->end();
    }
};

/// 0-based
template <typename T>
class ordered_multiset : private __gnu_pbds::tree<std::pair<T, unsigned>, __gnu_pbds::null_type, std::less<>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update> {
    using P = std::pair<T, unsigned>;
    using Base = __gnu_pbds::tree<P, __gnu_pbds::null_type, std::less<>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
    unsigned id = 0;

public:
    class iterator {
        friend class ordered_multiset;
        typename Base::const_iterator it;
        iterator(typename Base::const_iterator it) : it(it) {}

    public:
        iterator() = default;

        const T& operator*() const { return it->first; }
        const T* operator->() const { return &it->first; }

        iterator& operator++() { ++it; return *this; }
        iterator& operator--() { --it; return *this; }
        iterator operator++(int) { auto tmp = *this; ++*this; return tmp; }
        iterator operator--(int) { auto tmp = *this; --*this; return tmp; }

        bool operator==(const iterator& other) const { return it == other.it; }
        bool operator!=(const iterator& other) const { return it != other.it; }
    };
    using const_iterator = iterator;
    using Base::size;
    using Base::empty;
    iterator begin() const { return iterator(Base::begin()); }
    iterator end() const { return iterator(Base::end()); }
    void clear() { Base::clear(); id = 0; }
    iterator insert(const T& val) { return iterator(Base::insert({val, id++}).first); }
    const T& operator[](long long idx) const { return *find_by_order(idx); }
    iterator find_by_order(long long idx) const { return iterator(Base::find_by_order(idx)); }
    size_t order_of_key(const T& val) const { return Base::order_of_key({val, 0}); }
    iterator lower_bound(const T& val) const { return iterator(Base::lower_bound({val, 0})); }
    iterator upper_bound(const T& val) const { return iterator(Base::upper_bound({val, UINT_MAX})); }
    iterator find(const T& val) const {
        auto it = lower_bound(val);
        return it != end() && !std::less<>{}(val, *it) ? it : end();
    }
    bool contains(const T& val) const { return find(val) != end(); }
    size_t count(const T& val) const { return Base::order_of_key({val, UINT_MAX}) - order_of_key(val); }

    bool erase_one(const T& val) {
        auto it = find(val);
        if(it == end()) return false;
        Base::erase(*it.it);
        return true;
    }

    size_t erase(const T& val) {
        size_t cnt = 0;
        while(erase_one(val)) ++cnt;
        return cnt;
    }
};
