
let curried x = if x then 1 else 2
let named_fun = fun x -> if x then 1 else 2
let typed_fun : bool -> int = fun x -> if x then 1 else 2
let mapped xs = List.map (fun x -> if x then 1 else 2) xs
let returned x = fun y -> if y then x else 2
