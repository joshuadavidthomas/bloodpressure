
struct S {
    S() = delete;
    S(const S&) = default;
    ~S() = default;
    S& operator=(const S&) = default;
    void stop() = delete;
    virtual void pure() = 0;
    int run(int x) { if (x) { return 1; } return 0; }
};
