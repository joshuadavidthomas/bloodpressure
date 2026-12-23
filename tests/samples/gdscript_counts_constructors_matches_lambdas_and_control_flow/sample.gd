
extends Node

#region helpers
class Inner:
    static func clamp_sign(x: int) -> int:
        return 1 if x > 0 else -1
#endregion

func _init(n: int) -> void:
    match n:
        0:
            pass
        1, _:
            pass
        _, 2:
            pass
        _ when n < 0:
            pass
        _:
            pass

func check(x: int, active: bool) -> int:
    if x < 0 or not active:
        return -1
    elif x == 0 && active:
        return 0
    for i in range(x):
        while i > 2 and active:
            return i
    return 1

func filter_positive(items: Array) -> Array:
    return items.filter(func(v):
        if v > 0:
            return true
        return false
    )
