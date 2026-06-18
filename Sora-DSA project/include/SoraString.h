#pragma once
#include <cstring>
#include <cstdio>
#include <cctype>

class SoraString {
private:
    char* data;
    int   len;
    int   cap;

    void ensure(int needed) {
        if (needed < cap) return;
        int nc = (needed + 1) * 2;
        if (nc < 8) nc = 8;
        char* tmp = new char[nc];
        if (data && len > 0) memcpy(tmp, data, len);
        delete[] data;
        data    = tmp;
        cap     = nc;
        data[len] = '\0';
    }

public:
    SoraString() : data(nullptr), len(0), cap(0) { ensure(8); }

    SoraString(const char* s) : data(nullptr), len(0), cap(0) {
        int l = s ? (int)strlen(s) : 0;
        ensure(l + 1);
        if (l > 0) memcpy(data, s, l);
        len      = l;
        data[len] = '\0';
    }

    SoraString(const SoraString& o) : data(nullptr), len(0), cap(0) {
        ensure(o.len + 1);
        if (o.len > 0) memcpy(data, o.data, o.len);
        len      = o.len;
        data[len] = '\0';
    }

    SoraString& operator=(const SoraString& o) {
        if (this == &o) return *this;
        ensure(o.len + 1);
        if (o.len > 0) memcpy(data, o.data, o.len);
        len      = o.len;
        data[len] = '\0';
        return *this;
    }

    SoraString& operator=(const char* s) {
        int l = s ? (int)strlen(s) : 0;
        ensure(l + 1);
        if (l > 0) memcpy(data, s, l);
        len      = l;
        data[len] = '\0';
        return *this;
    }

    ~SoraString() { delete[] data; }

    SoraString operator+(const SoraString& o) const {
        SoraString r;
        r.ensure(len + o.len + 1);
        if (len > 0) memcpy(r.data, data, len);
        if (o.len > 0) memcpy(r.data + len, o.data, o.len);
        r.len      = len + o.len;
        r.data[r.len] = '\0';
        return r;
    }
    SoraString operator+(const char* s) const { return *this + SoraString(s); }
    SoraString& operator+=(const SoraString& o) { *this = *this + o; return *this; }
    SoraString& operator+=(const char* s)        { *this = *this + s; return *this; }

    bool operator==(const SoraString& o) const { return strcmp(data ? data : "", o.data ? o.data : "") == 0; }
    bool operator==(const char* s)       const { return strcmp(data ? data : "", s ? s : "") == 0; }
    bool operator!=(const SoraString& o) const { return !(*this == o); }
    bool operator!=(const char* s)       const { return !(*this == s); }

    char  operator[](int i) const { return data[i]; }
    char& operator[](int i)       { return data[i]; }

    int  length() const { return len; }
    bool empty()  const { return len == 0; }
    const char* c_str() const { return data ? data : ""; }

    bool containsCI(const char* needle) const {
        if (!needle || !data || !needle[0]) return false;
        int nl = (int)strlen(needle);
        if (nl > len) return false;
        for (int i = 0; i <= len - nl; i++) {
            bool ok = true;
            for (int j = 0; j < nl && ok; j++)
                ok = tolower((unsigned char)data[i+j]) == tolower((unsigned char)needle[j]);
            if (ok) return true;
        }
        return false;
    }

    SoraString toLower() const {
        SoraString r(*this);
        for (int i = 0; i < r.len; i++)
            r.data[i] = (char)tolower((unsigned char)r.data[i]);
        return r;
    }

    SoraString trim() const {
        int s = 0, e = len - 1;
        while (s <= e && isspace((unsigned char)data[s])) s++;
        while (e >= s && isspace((unsigned char)data[e])) e--;
        if (s > e) return SoraString("");
        char* tmp = new char[e - s + 2];
        memcpy(tmp, data + s, e - s + 1);
        tmp[e - s + 1] = '\0';
        SoraString r(tmp);
        delete[] tmp;
        return r;
    }
};
