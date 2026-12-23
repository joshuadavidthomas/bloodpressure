
function Test-LogicalOps {
    param($Obj, $A, $B, $C)
    $x = $A -and $B -and $C
    $y = $A -and $B -or $C
    $Obj.Check($A -and $B -or $C)
    $z = $A -xor $B
    return $x
}

filter Select-Positive {
    if ($_ -gt 0) { $_ }
}

class Greeter {
    [string]$Name

    Greeter([string]$name) {
        $this.Name = $name
    }

    [string] Greet([bool]$Loud) {
        if ($Loud) { return $this.Name.ToUpper() }
        return $this.Name
    }
}
