def bare
  raise ArgumentError, "a"
  fail
end

def qualified
  obj.raise "a"
  Kernel.exit
  obj.fail
end
