
interface Shape {
    double area();
    default boolean empty() { if (area() == 0) { return true; } return false; }
}

abstract class Base {
    abstract void run();
    native int peek();
}
