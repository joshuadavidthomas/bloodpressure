handler = lambda xs: [x for x in xs if x > 0] if xs else []

class C:
    check = lambda self, x: x > 0 and x < 9

def outer(x):
    f = lambda y: 1 if y > 0 else 0
    return f(x)
