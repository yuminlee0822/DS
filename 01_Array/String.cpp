#include <iostream>
using namespace std;

class String {
private:
    char* p;
    int len;
public:
    String(int n=0);
    String(const char* init);
    ~String() { delete[] p; }

    bool operator ==(const String& src);
    String& operator =(const String& src);
    String& operator =(const char* src);

    int length() { return len; }
    String substr(int i, int j);
    int find(String pat);
};

String::String(int n) {
    len = n;
    p = new char[len];
}
String::String(const char* init) {
    len = 0;
    while(init[len] != '\0') { len++; }
    p = new char[len];
    for(int i = 0; i < len; i++) p[i] = init[i];
}

