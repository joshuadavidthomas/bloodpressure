
guarded n = case n of
  0 -> 0
  _ | n > 0 -> 1
  _ -> 2

plain n = case n of
  0 -> 0
  _ | otherwise -> 2
