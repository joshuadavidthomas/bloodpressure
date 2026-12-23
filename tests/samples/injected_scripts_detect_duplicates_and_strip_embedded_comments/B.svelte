<script lang="ts">
function scoreB(values: number[]): number {
  let sum = 0;
  for (const val of values) {
    if (val > 0 && val < 100) {
      sum += val * 2;
    } else if (val >= 100) {
      sum += val + 10;
    }
  }
  return sum;
}
</script>
