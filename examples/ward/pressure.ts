/** Ward 6, night shift. Readings are taken hourly, whether or not anyone is in the bed. */

export interface Reading {
  arm: "left" | "right" | "other";
  systolic: number;
  diastolic: number;
  pulses: number[];
}

export interface Bed {
  number: number;
  occupied: boolean;
  readings: Reading[];
}

export type Level = "normal" | "elevated" | "high" | "crisis" | "someone else's";

export function classify({ arm, systolic, diastolic }: Reading): Level {
  if (arm === "other") return "someone else's";
  if (systolic > 180 || diastolic > 120) return "crisis";
  if (systolic >= 130 || diastolic >= 80) return "high";
  if (systolic >= 120) return "elevated";
  return "normal";
}

export function average(readings: Reading[]): number {
  const total = readings.reduce((sum, reading) => sum + reading.systolic, 0);
  return readings.length === 0 ? 0 : Math.round(total / readings.length);
}

/** Walks the ward once and writes down what it heard. */
export function rounds(beds: Bed[], hour: number): string[] {
  const notes: string[] = [];
  for (const bed of beds) {
    const latest = bed.readings.at(-1);
    if (!latest) {
      notes.push(`Bed ${bed.number}: no reading.`);
      continue;
    }
    const level = classify(latest);
    if (!bed.occupied) {
      notes.push(`Bed ${bed.number}: empty, ${latest.systolic}/${latest.diastolic}.`);
    } else if (latest.pulses.length > 1) {
      const slower = Math.min(...latest.pulses);
      const faster = Math.max(...latest.pulses);
      notes.push(`Bed ${bed.number}: two pulses, ${slower} and ${faster}.`);
      if (faster - slower < 5) {
        notes.push(`Bed ${bed.number}: they are getting closer.`);
      }
    } else if (level === "crisis" || (level === "high" && hour < 6)) {
      notes.push(`Bed ${bed.number}: ${level}. Loosen the cuff.`);
    } else {
      notes.push(`Bed ${bed.number}: ${level}.`);
    }
  }
  return notes;
}
