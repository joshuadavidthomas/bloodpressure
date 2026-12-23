
defmodule M do
  def bare do
    with {:ok, a} <- f() do
      a
    end
  end

  def body_if do
    with {:ok, a} <- f() do
      if a > 0, do: 1, else: 2
    end
  end

  def chained do
    with {:ok, a} <- f(), {:ok, b} <- g(a) do
      a + b
    else
      {:error, e} -> e
    end
  end

  def wildcard do
    with {:ok, a} <- f() do
      a
    else
      {:error, e} -> e
      :timeout -> 0
      _ -> nil
    end
  end

  def keyword do
    with {:ok, a} <- f(), do: a
  end

  def keyword_else do
    with {:ok, a} <- f(), {:ok, b} <- g(a), do: a + b, else: ({:error, e} -> e; _ -> 0)
  end
end
