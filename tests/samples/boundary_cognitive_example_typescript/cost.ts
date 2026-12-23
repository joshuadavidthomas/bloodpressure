
function costBad(paid: boolean, inStock: boolean, express: boolean): number {
  if (paid) {
    if (inStock) {
      if (express) {
        return 20;
      } else {
        return 5;
      }
    } else {
      return 0;
    }
  } else {
    return 0;
  }
}

const costGood = (paid: boolean, inStock: boolean, express: boolean): number => {
  if (!paid || !inStock) {
    return 0;
  }
  if (express) {
    return 20;
  } else {
    return 5;
  }
};
