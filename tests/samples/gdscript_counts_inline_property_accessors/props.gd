
var road: Node:
    set(value):
        if road:
            road.queue_free()
        road = value
        if road:
            road.show()

var closed: bool:
    get:
        return curve != null and curve.closed
    set(value):
        if curve:
            curve.closed = value

var delegated: int: set = _set_delegated

func _set_delegated(v: int) -> void:
    delegated = v
