
def label(n):
    match n:
        case 0:
            return 0
        case 1:
            return 1
        case _:  # anything else
            return 2

def inline_suite(n):
    match n:
        case 0: return 0
        case 1: return 1
        case _: return 2
