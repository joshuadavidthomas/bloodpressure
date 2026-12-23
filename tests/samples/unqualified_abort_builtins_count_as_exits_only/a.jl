function bare()
    error("a")
    throw(ErrorException("b"))
end

function qualified()
    Base.error("a")
    Base.exit(1)
end
