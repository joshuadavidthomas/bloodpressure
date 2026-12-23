local function f(x)
  repeat
    x = x - 1
  until x < 0
  if x then
    return 1
  elseif x == 2 then
    return 2
  end
end
