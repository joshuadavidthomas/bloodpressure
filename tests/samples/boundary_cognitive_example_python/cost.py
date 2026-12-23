
def cost_bad(paid: bool, in_stock: bool, express: bool) -> int:
    if paid:
        if in_stock:
            if express:
                return 20
            else:
                return 5
        else:
            return 0
    else:
        return 0

def cost_good(paid: bool, in_stock: bool, express: bool) -> int:
    if not paid or not in_stock:
        return 0
    if express:
        return 20
    else:
        return 5
