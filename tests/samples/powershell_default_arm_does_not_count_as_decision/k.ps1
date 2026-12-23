
function Get-Kind {
    param([string]$Name)
    switch ($Name) {
        "a" { return 1 }
        "default" { return 2 }
        default { return 0 }
    }
}
