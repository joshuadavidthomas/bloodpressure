
def arrow_brace(ok)
  -> { return 1 if ok }
end

def arrow_do(ok)
  -> do
    return 1 if ok
  end
end

def lambda_brace(ok)
  lambda { return 1 if ok }
end

def lambda_do(ok)
  lambda do
    return 1 if ok
  end
end

def kernel_lambda(ok)
  Kernel.lambda { return 1 if ok }
end

def block_in_lambda(items)
  -> { items.each { |x| return x if x } }
end
