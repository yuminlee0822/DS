#include <iostream>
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
    String operator +(const String& src);  // concatenation

    int length() { return len; }
    String substr(int i, int j);
    int find(String pat);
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