
shader_type spatial;
render_mode unshaded;

uniform float cutoff : hint_range(0.0, 1.0) = 0.1;

float pick(float a, float b, bool flag) {
    return flag ? a : b;
}

void fragment() {
    if (ALPHA < cutoff || !FRONT_FACING) {
        discard;
    }
    float sum = 0.0;
    int i = 0;
    while (i < 4) {
        if (i > 2 && FRONT_FACING) {
            sum += 1.0;
        }
        i++;
    }
    ALBEDO = vec3(pick(sum, 0.0, true));
}
