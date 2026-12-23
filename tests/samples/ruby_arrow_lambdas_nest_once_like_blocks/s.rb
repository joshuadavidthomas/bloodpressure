
def arrow_brace(ok)
  -> { 1 if ok }
end

def arrow_do(ok)
  -> do
    1 if ok
  end
end

def arrow_params(ok)
  ->(x) { x if ok }
end

def lambda_call(ok)
  lambda { 1 if ok }
end

def brace_block(items, ok)
  items.each { |x| x if ok }
end

def do_block(items, ok)
  items.each do |x|
    x if ok
  end
end

def index_block(items, ok)
  items[0] { 1 if ok }
end
