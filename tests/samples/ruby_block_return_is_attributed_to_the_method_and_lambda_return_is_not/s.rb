def first(items)
  items.each do |x|
    return x if x > 0
  end
  nil
end

def make(ok)
  lambda { return 1 if ok }
end
