// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exclusion - before it reaches the ledger

export interface EmeaHullExclusion {
  exclusionNo: string;
  hullRef: string;
  portOfDischarge: string;
  voyageRef: string;
  vesselName: string;
  lineCount: number;
  expiryDate: string;
  grossAmount: number;
  priority: number;
  updatedTs?: string;
  reserveAmount: number;
  lienFlag: boolean;
  ratePct: number;
}

export const EMEA_HULL_EXCLUSION_FIELDS = ['exclusionNo', 'hullRef', 'portOfDischarge', 'voyageRef', 'vesselName', 'lineCount', 'expiryDate', 'grossAmount', 'priority', 'updatedTs', 'reserveAmount', 'lienFlag', 'ratePct'] as const;

/** Emea hull exclusion flags so finance can reconcile. */
export function isEmeaHullExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion reverses once the treaty year rolls over. */
export function isEmeaHullExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion loads once the treaty year rolls over. */
export function isEmeaHullExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion re-rates for the nightly close. */
export function isEmeaHullExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion posts when the vessel changes flag. */
export function isEmeaHullExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion approves for the monthly bordereau. */
export function isEmeaHullExclusionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion recalculates when the vessel changes flag. */
export function isEmeaHullExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion flags before it reaches the ledger. */
export function isEmeaHullExclusionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion archives so finance can reconcile. */
export function isEmeaHullExclusionWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion reconciles when the vessel changes flag. */
export function isEmeaHullExclusionWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion reports on for the monthly bordereau. */
export function isEmeaHullExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion reverses for sanction screening. */
export function isEmeaHullExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion validates for the nightly close. */
export function isEmeaHullExclusionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion recalculates for the quarter-end accrual. */
export function isEmeaHullExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

