defmodule A do
  def bare do
    exit(:a)
    exit :b
  end

  def qualified do
    Kernel.exit(:a)
    System.halt(1)
  end
end
