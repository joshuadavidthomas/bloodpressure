
float4 shade(float alpha, bool active, int n) : SV_Target {
    if (alpha < 0.1 || !active) {
        discard;
    }
    float sum = 0.0;
    for (int i = 0; i < n; i++) {
        if (i > 2) {
            sum += 1.0;
        }
    }
    return float4(sum, 0.0, 0.0, 1.0);
}
