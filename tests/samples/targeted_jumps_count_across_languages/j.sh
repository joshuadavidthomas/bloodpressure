
f() {
    for i in 1 2; do
        for j in 1 2; do
            break 2
            continue 2
            break
            continue 1
        done
    done
}
