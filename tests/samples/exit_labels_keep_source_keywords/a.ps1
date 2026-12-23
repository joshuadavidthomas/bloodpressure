function f($x) {
  if ($x) { return 1 }
  if ($x -gt 2) { throw 'no' }
  exit 3
}
