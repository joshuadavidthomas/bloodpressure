<script lang="ts">
function scoreA(items: number[]): number {
  // comment only in A
  let total = 0;
  for (const item of items) {
    if (item > 0 && item < 100) {
      total += item * 2;
    } else if (item >= 100) {
      total += item + 10;
    }
  }
  return total;
}
</script>
