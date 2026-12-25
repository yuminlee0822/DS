#include <iostream>
#include <cstdlib>
using namespace std;

class String {
private:
    char* p;
    int len;
public:
    String(int n=0);
    String(const String& src);              // copy constructor
    String(const char* init);               // String s = "~~"
    ~String() { delete[] p; }

    bool operator ==(const String& src);
    String& operator =(const String& src);  // s1 = s2
    String& operator =(const char* src);    // s = "~~"
    String operator +(const String& src);   // concatenation

    int length() { return len; }
    String substr(int i, int j);
    int find(const String& pat);            // return the starting index of substring if it matches the pattern(=pat)
                                            // time complexity of O(mn) (length of this * length of pat)
};

String::String(int n) {
    len = n;
    p = new char[len];
}
String::String(const String& src) {
    len = src.len;
    p = new char[len];

    for(int i = 0; i < len; i++) p[i] = src.p[i];
}
String::String(const char* init) {
    len = 0;
    while(init[len] != '\0') { len++; }
    p = new char[len];
    for(int i = 0; i < len; i++) p[i] = init[i];
}

bool String::operator ==(const String& src) {
    if(len != src.len) return false;

    for(int i = 0; i < len; i++) if(p[i] != src.p[i]) return false;
    return true;
}
String& String::operator =(const String& src) {
    if(this == &src) return *this;  // s1 = s1;

    delete[] p;
    len = src.len;
    p = new char[len];

    for(int i = 0; i < len; i++) p[i] = src.p[i];
    return *this;
}
String& String::operator =(const char* src) {
    delete[] p;
    len = 0;

    while(src[len] != '\0') { len++; }
    p = new char[len];

    for(int i = 0; i < len; i++) p[i] = src[i];
    return *this;
}
String String::operator +(const String& src) {
    String s(len+src.len);
    for(int i = 0; i < len; i++) s.p[i] = p[i];
    for(int i = 0; i < src.len; i++) s.p[i+len] = src.p[i];
    return s;
}

String String::substr(int i, int j) {
    if(i < 0 || i >= len || j < 0 || i+j-1 >= len) { cout << "ERROR: Index out of range\n"; exit(1); }

    String s(j);
    for(int idx = 0; idx < j; idx++) s.p[idx] = p[idx + i];
    return s;
}
int String::find(const String& pat) {
    if(pat.len > len) return -1;

    for(int i = 0; i <= len-pat.len; i++) {
        if(substr(i, pat.len) == pat) return i;
    }
    return -1;
}