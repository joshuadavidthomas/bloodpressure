
object Labels {
  def guarded(n: Int): Int = n match {
    case 0 => 0
    case _ if n > 0 => 1
    case _ => 2
  }

  def plain(n: Int): Int = n match {
    case 0 => 0
    case _ => 2
  }
}
