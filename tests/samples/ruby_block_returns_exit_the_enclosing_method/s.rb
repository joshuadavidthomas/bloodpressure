
def brace_block(items)
  items.each { |x| return x if x > 0 }
  nil
end

def do_block(items)
  items.each do |x|
    return x if x > 0
  end
end

def index_block(items, ok)
  items[0] { return 1 if ok }
end

def proc_block(ok)
  proc { return 1 if ok }
end

def ends_in_block(items)
  items.each { |x| return x }
end
