<script setup lang="ts">
function compute(x: number, active: boolean): number {
  if (!active || x < 0) {
    return 0;
  }
  return x > 10 ? 10 : x;
}
</script>

<script>
function helper(flag) {
  if (flag) {
    return 1;
  }
  return 0;
}
</script>

<template><div>{{ compute(5, true) }}</div></template>
