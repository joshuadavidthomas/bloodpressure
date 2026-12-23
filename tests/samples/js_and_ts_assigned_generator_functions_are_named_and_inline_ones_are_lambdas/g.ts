
const assigned = function* (x) {
  if (x) return 1;
}

class C {
  field = function* (x) {
    if (x) return 1;
  }
}

function outer(items) {
  return run(function* (x) {
    if (x) return 1;
  });
}
