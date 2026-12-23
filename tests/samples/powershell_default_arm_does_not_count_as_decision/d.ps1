
function Get-Label {
    param([int]$N)
    switch ($N) {
        0 { return 0 }
        1 { return 1 }
        Default { return 2 }
    }
}
