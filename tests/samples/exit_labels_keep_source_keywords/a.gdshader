shader_type spatial;
void fragment() {
  if (ALPHA < 0.5) { discard; }
}
