
f(x::T) where T = x > 0 ? x : -x
g(x::T)::T where T = x > 0 ? x : -x
h(x)::Int = x > 0 ? x : -x
