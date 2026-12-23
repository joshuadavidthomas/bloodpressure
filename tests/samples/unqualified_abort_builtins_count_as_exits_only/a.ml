let bare x = raise Not_found; failwith "a"
let qualified x = Stdlib.raise Not_found; Stdlib.failwith "a"
