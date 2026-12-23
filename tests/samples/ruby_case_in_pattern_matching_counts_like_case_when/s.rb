
def label(value)
  case value
  in 0 then "zero"
  in Integer => n if n > 1 then "many"
  in String unless value.empty? then "text"
  else "other"
  end
end

def no_else(value)
  case value
  in 0 then "zero"
  in 1 then "one"
  end
end
