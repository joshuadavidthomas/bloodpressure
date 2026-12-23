
class V {
    public static V operator +(V a, V b) { if (a == null) { return b; } return a; }
    public static bool operator ==(V a, V b) => a is null ? b is null : true;
    public static implicit operator int(V v) { if (v == null) { return 0; } return 1; }
    public static extern V operator -(V a);
}
