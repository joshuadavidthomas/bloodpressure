
let guarded n = match n with
  | 0 -> 0
  | _ when n > 0 -> 1
  | _ -> 2

let plain n = match n with
  | 0 -> 0
  | _ -> 2
