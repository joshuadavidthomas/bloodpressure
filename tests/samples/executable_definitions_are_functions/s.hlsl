
struct S {
    ~S() { if (p) { release(); } }
    bool operator==(const S& o) const { if (p) { return true; } return false; }
    S& self(int x) { if (x) { return *this; } return *this; }
    int **pp(int x) { if (x) { return 0; } return 0; }
    explicit operator bool() const { if (p) { return true; } return false; }
};
S::~S() { if (p) { release(); } }
bool S::operator<(const S& o) const { if (p) { return true; } return false; }
S& S::ref(int x) { if (x) { return *this; } return *this; }
int **twice(int x) { if (x) { return 0; } return 0; }
int &free_ref(int x) { if (x) { return g; } return g; }
int ns::S::nested(int x) { if (x) { return 1; } return 0; }
