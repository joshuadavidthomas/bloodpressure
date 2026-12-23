<?php
function f($x) {
    if ($x) {
        goto done;
    }
    done:
    return 1;
}
