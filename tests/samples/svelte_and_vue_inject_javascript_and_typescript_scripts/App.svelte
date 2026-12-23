<script lang="ts">
function compute(x: number, active: boolean): number {
  if (!active || x < 0) {
    return 0;
  }
  return x > 10 ? 10 : x;
}
</script>

<style lang="scss">
.ignored { color: red; }
</style>

<div>{compute(5, true)}</div>
