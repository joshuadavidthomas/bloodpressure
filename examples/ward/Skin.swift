/// Ward 6, dermatology. Skin is measured on admission and again on the way out.

struct Patch {
    var area: Double
    var warmth: Double
    var isListening = false
}

enum Treatment {
    case none
    case stitch(count: Int)
    case fold
    case apologize
}

/// How much skin is left over once the patient is covered.
func surplus(_ patches: [Patch], covering body: Double) -> Double {
    max(0, patches.reduce(0) { $0 + $1.area } - body)
}

func treat(_ patch: Patch, tension: Double) -> Treatment {
    guard patch.warmth > 30 else { return .none }
    if patch.isListening {
        return .apologize
    }
    return tension > 1 ? .stitch(count: Int(patch.area * tension)) : .fold
}

/// Stretches the patches over the body, warmest first, until it stops showing.
func cover(_ body: Double, with patches: [Patch]) -> [Patch] {
    var used: [Patch] = []
    var bare = body
    for var patch in patches.sorted(by: { $0.warmth > $1.warmth }) {
        if bare <= 0 { break }
        while patch.area < bare && patch.warmth > 30 {
            patch.area *= 1.1
            patch.warmth -= 1
        }
        if !patch.isListening || used.isEmpty {
            bare -= patch.area
            used.append(patch)
        }
    }
    return used
}
