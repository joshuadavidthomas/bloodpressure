
function guarded(n: int) -> int {
  match (n) {
    0 => 0,
    _ if n > 0 => 1,
    _ => 2,
  }
}

function plain(n: int) -> int {
  match (n) {
    0 => 0,
    _ => 2,
  }
}
