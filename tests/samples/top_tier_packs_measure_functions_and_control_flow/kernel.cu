
__global__ void scale(float* data, int n, bool active) {
    if (!active || n <= 0) {
        return;
    }
    for (int i = 0; i < n; i++) {
        if (data[i] > 0.0f) {
            data[i] *= 2.0f;
        }
    }
}
