
# Header comment
arrow_fn <- function(x, y) {
    stopifnot(length(x) > 0)
    if (!is.null(x) && y > 0 || y == -1) {
        return(x[x > 0 & x < 10 | x == 99])
    }
    stop("bad input")
}

equals_fn = function(items) {
    total <- 0
    for (item in items) {
        total <- total + item
    }
    while (total > 10) {
        total <- total - 1
    }
    repeat {
        total <- total + 1
        if (total >= 5) break
    }
    return(total)
}

super_fn <<- \(xs) {
    lapply(xs, \(x) {
        if (x > 0) x else 0
    })
}

classify <- function(x) {
    if (x < 0) {
        return(-1)
    } else if (x == 0) {
        return(0)
    } else {
        return(1)
    }
}
