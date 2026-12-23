
local function scale(n: number, active: boolean): number
    if not active or n <= 0 then
        return 0
    end
    local total = 0
    for i = 1, n do
        if i > 2 then
            total += i
        end
    end
    return total
end
