
class A {
    int braceless(int x) {
        if (x > 0) foo(); else bar();
        return 0;
    }

    int chain(int x) {
        if (x > 0) foo(); else if (x < 0) bar(); else baz();
        return 0;
    }

    int elseExit(int x) {
        if (x > 0) foo(); else return 1;
        return 0;
    }
}
