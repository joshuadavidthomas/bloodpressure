
def scale(n, active):
    if not active or n <= 0:
        return 0
    total = 0
    for i in range(n):
        if i > 2:
            total += i
    return total
