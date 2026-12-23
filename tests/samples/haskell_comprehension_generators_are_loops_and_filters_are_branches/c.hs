
pairs xs = [x + y | x <- xs, y <- xs, x > 3]

zipped xs ys = [x | x <- xs, let z = x, z > 0 | y <- ys]

sign x
  | x > 0 = 1
  | otherwise = 2

positives xs
  | null xs = []
  | otherwise = [x | x <- xs, x > 0]
