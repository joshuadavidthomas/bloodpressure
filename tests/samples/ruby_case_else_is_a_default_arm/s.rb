
def label(n)
  case n
  when 0 then "zero"
  when 1 then "one"
  else "many"
  end
end

def nested_in_when(n, ok)
  case n
  when 0
    "zero" if ok
  else
    "many"
  end
end

def nested_in_else(n, ok)
  case n
  when 0
    "zero"
  else
    "many" if ok
  end
end

def plain_if(ok)
  if ok then 1 else 2 end
end
