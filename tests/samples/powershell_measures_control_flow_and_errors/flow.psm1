
<#
.SYNOPSIS
    Sample PowerShell metrics test.
#>
function Test-ElseIfChain {
    [CmdletBinding()]
    param([int]$Code, [switch]$Strict)
    if ($Code -eq 1 -and -not $Strict) {
        return "one"
    }
    elseif ($Code -eq 2 -or $Code -eq 3) {
        return "two-or-three"
    }
    elseif ($Code -eq 4 -AND $Strict) {
        return "four"
    }
    else {
        throw "unexpected"
    }
}

function Test-LoopsAndLabels {
    param([int[]]$Items)
    $sum = 0
    for ($i = 0; $i -lt $Items.Length; $i++) { $sum += $Items[$i] }
    :outer foreach ($item in $Items) {
        $j = 0
        while ($j -lt $item) {
            if ($j -eq 5) { break :outer }
            $j++
        }
    }
    do { $sum-- } until ($sum -le 0)
    return $sum
}

function Test-TryCatchTrap {
    trap [System.IO.IOException] { return "trapped" }
    try { Get-Content "missing.txt" -ErrorAction Stop }
    catch [System.IO.FileNotFoundException] { return "not-found" }
    catch { exit 1 }
    finally {
        # cleanup comment
        Write-Verbose "done"
    }
}
