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

    bool operator ==(const String& src) const;
    String& operator =(const String& src);          // s1 = s2
    String& operator =(const char* src);            // s = "~~"
    String operator +(const String& src) const;     // concatenation

    int length() const { return len; }
    String substr(int i, int j) const;
    int find(const String& pat) const;            // return the starting index of substring if it matches the pattern(=pat)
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

bool String::operator ==(const String& src) const {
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
String String::operator +(const String& src) const {
    String s(len+src.len);
    for(int i = 0; i < len; i++) s.p[i] = p[i];
    for(int i = 0; i < src.len; i++) s.p[i+len] = src.p[i];
    return s;
}

String String::substr(int i, int j) const {
    if(i < 0 || i >= len || j < 0 || i+j-1 >= len) { cout << "ERROR: Index out of range\n"; exit(1); }

    String s(j);
    for(int idx = 0; idx < j; idx++) s.p[idx] = p[idx + i];
    return s;
}
int String::find(const String& pat) const {
    if(pat.len > len) return -1;

    for(int i = 0; i <= len-pat.len; i++) {
        if(substr(i, pat.len) == pat) return i;
    }
    return -1;
}

int main() {
    // Test constructors
    String s1 = "Hello";
    String s2("World");
    String s3(s1);
    String s4;

    cout << boolalpha;

    cout << "=== Constructor Test ===\n";
    cout << "Length of s1: " << s1.length() << endl; // 5
    cout << "Length of s2: " << s2.length() << endl; // 5
    cout << "Length of s4: " << s4.length() << endl; // 0
    cout << "s1 == s3: " << (s1 == s3) << endl;      // true

    // Test equality operator
    cout << "\n=== Equality Test ===\n";
    cout << "s1 == s2: " << (s1 == s2) << endl; // false
    cout << "s1 == \"Hello\": " << (s1 == "Hello") << endl; // true

    // Test assignment operators
    cout << "\n=== Assignment Test ===\n";
    s4 = s1;
    cout << "s4 == s1: " << (s4 == s1) << endl; // true

    s4 = "Programming";
    cout << "s4 == \"Programming\": "
         << (s4 == "Programming") << endl; // true
    cout << "Length of s4: " << s4.length() << endl; // 11

    // Test concatenation operator
    cout << "\n=== Concatenation Test ===\n";
    String s5 = s1 + " " + s2;
    cout << "s5 == \"Hello World\": "
         << (s5 == "Hello World") << endl; // true
    cout << "Length of s5: " << s5.length() << endl; // 11

    // Test substring extraction
    cout << "\n=== Substring Test ===\n";
    cout << "substr(0, 5) == \"Hello\": "
         << (s5.substr(0, 5) == "Hello") << endl; // true
    cout << "substr(6, 5) == \"World\": "
         << (s5.substr(6, 5) == "World") << endl; // true

    // Test pattern matching
    cout << "\n=== Find Test ===\n";
    cout << "Find \"Hello\": " << s5.find("Hello") << endl; // 0
    cout << "Find \"lo\": " << s5.find("lo") << endl; // 3
    cout << "Find \"World\": " << s5.find("World") << endl; // 6
    cout << "Find \"ABC\": " << s5.find("ABC") << endl; // -1
    cout << "Find \"Hello World\": "
         << s5.find("Hello World") << endl; // 0

    // Test deep copy
    cout << "\n=== Deep Copy Test ===\n";
    String s6(s1);
    s1 = "Goodbye";
    cout << "s6 == \"Hello\": " << (s6 == "Hello") << endl; // true
    cout << "s1 == s6: " << (s1 == s6) << endl; // false

    return 0;
}