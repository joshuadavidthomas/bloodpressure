
sign <- function(x) {
    if (x > 0) return(1) else return(-1)
}

else_loop <- function(xs) {
    if (length(xs) == 0) 0 else for (x in xs) print(x)
}
