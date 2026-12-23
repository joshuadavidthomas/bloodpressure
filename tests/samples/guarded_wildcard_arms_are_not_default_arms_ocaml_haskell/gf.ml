
let guarded = function
  | 0 -> 0
  | _ when true -> 1
  | _ -> 2

let plain = function
  | 0 -> 0
  | _ -> 2
