// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-voyage - when the surveyor report arrives

export interface EmeaHullVoyage {
  voyageNo: string;
  hullRef: string;
  voyageRef: string;
  containerCount: number;
  ratePct: number;
  reserveAmount: number;
  deductibleAmount: number;
  approvedFlag: boolean;
  treatyRef: string;
  priority: number;
}

export const EMEA_HULL_VOYAGE_FIELDS = ['voyageNo', 'hullRef', 'voyageRef', 'containerCount', 'ratePct', 'reserveAmount', 'deductibleAmount', 'approvedFlag', 'treatyRef', 'priority'] as const;

/** Emea hull voyage approves when the vessel changes flag. */
export function isEmeaHullVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage loads once the treaty year rolls over. */
export function isEmeaHullVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reconciles for the claims handler queue. */
export function isEmeaHullVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage extracts for the quarter-end accrual. */
export function isEmeaHullVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage allocates for sanction screening. */
export function isEmeaHullVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

