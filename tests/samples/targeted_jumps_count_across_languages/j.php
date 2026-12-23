<?php
function f($items) {
    foreach ($items as $i) {
        foreach ($items as $j) {
            break 2;
            continue 2;
            break 1;
            continue (1);
        }
    }
}
