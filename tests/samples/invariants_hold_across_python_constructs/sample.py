
def process(items, flag_a, flag_b):
    total = 0
    for item in items:
        if flag_a and flag_b or item > 10:
            total += 1
        elif item < 0:
            try:
                total += 100 // item
            except ZeroDivisionError:
                raise ValueError('zero')
        else:
            total += item if item > 2 else 0
    else:
        total += 1

    match total:
        case 0:
            return -1
        case 1:
            return 1
        case _:
            return total

def only_lambda_logic(items):
    return any(map(lambda x: x == 1 or x == 2, items))
