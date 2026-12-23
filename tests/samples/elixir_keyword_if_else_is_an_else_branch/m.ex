
defmodule M do
  def parens(x) do
    if(x, do: 1, else: 2)
  end

  def bare(x) do
    if x, do: 1, else: 2
  end

  def negated(x) do
    unless x, do: 1, else: 2
  end

  def no_else(x) do
    if x, do: 1
  end

  def nested(x, y) do
    if x, do: 1, else: if(y, do: 2, else: 3)
  end

  def block_nested(x, y) do
    if x do
      1
    else
      if y do
        2
      else
        3
      end
    end
  end

  def block(x) do
    if x do
      1
    else
      2
    end
  end
end
