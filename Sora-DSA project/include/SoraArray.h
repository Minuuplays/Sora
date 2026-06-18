#pragma once

template<typename T>
class SoraArray {
private:
    T*  buf;
    int sz;
    int cap;

    void grow() {
        int nc = (cap == 0) ? 4 : cap * 2;
        T* tmp = new T[nc];
        for (int i = 0; i < sz; i++) tmp[i] = buf[i];
        delete[] buf;
        buf = tmp;
        cap = nc;
    }

public:
    SoraArray() : buf(nullptr), sz(0), cap(0) {}

    SoraArray(const SoraArray& o) : buf(nullptr), sz(0), cap(0) {
        for (int i = 0; i < o.sz; i++) push(o.buf[i]);
    }

    SoraArray& operator=(const SoraArray& o) {
        if (this == &o) return *this;
        delete[] buf; buf = nullptr; sz = 0; cap = 0;
        for (int i = 0; i < o.sz; i++) push(o.buf[i]);
        return *this;
    }

    ~SoraArray() { delete[] buf; }

    void push(const T& v) { if (sz == cap) grow(); buf[sz++] = v; }
    T&       operator[](int i)       { return buf[i]; }
    const T& operator[](int i) const { return buf[i]; }
    int  size()  const { return sz; }
    bool empty() const { return sz == 0; }
    void clear() { sz = 0; }
};
