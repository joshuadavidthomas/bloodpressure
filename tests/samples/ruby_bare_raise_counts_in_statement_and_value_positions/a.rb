def f(x)
  raise if x
  x or fail
  begin
    g
  rescue
    raise
  end
end
