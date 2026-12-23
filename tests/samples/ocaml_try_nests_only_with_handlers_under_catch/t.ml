
let protected_if x =
  try if x then 1 else 2 with Not_found -> 3

let handler_if x =
  try 1 with Not_found -> if x then 1 else 2

let handlers s =
  try int_of_string s with
  | Not_found -> 1
  | Failure m when m = "" -> 2
  | _ -> 3

let handler_match x =
  try 1 with
  | Not_found -> (match x with 0 -> 1 | _ -> 2)
