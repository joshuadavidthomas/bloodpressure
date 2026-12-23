
local single = function(x)
  if x then return 1 end
end

M.dotted = function(x)
  if x then return 1 end
end

plain = function(x)
  if x then return 1 end
end

local first, rest = function(x)
  if x then return 1 end
end, 2

local function local_second()
  local a, b = 1, function(x)
    if x then return 1 end
  end
end

function global_second()
  c, d = 1, function(x)
    if x then return 1 end
  end
end
