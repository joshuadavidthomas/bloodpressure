class C {
    public int Auto { get; set; }
    public int InitOnly { get; init; }
    public int Seeded { get; } = 3;
    public int Arrow => ready ? 1 : 2;
    public int Block
    {
        get { if (ready) return 1; return 2; }
        set { if (value > 0 && ready) count = value; }
    }
    public int Expr { get => ready ? 1 : 2; init => count = value > 0 ? value : 0; }
    public int this[int i] { get { return i > 0 ? 1 : 0; } }
    public int this[string s] => s == null ? 0 : 1;
}
interface I { int P { get; set; } }
abstract class K { public abstract int Q { get; } }
