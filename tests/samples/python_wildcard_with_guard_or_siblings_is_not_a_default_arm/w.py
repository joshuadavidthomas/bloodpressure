
def guarded(n):
    match n:
        case _ if n > 0:
            return 1
        case _:
            return 0

def sequence(p):
    match p:
        case 1, _:
            return 1
        case _:
            return 0

def wildcard_first_sequence(p):
    match p:
        case _, 1:
            return 1
        case _:
            return 0

def singleton_sequence(p):
    match p:
        case _,:
            return 1
        case _:
            return 0
