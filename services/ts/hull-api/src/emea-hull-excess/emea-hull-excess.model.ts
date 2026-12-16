// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-excess - once the treaty year rolls over

export interface EmeaHullExcess {
  excessNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  grossAmount: number;
  settlementDate: string;
  insuredName: string;
  vesselName: string;
  countryCode: string;
  ratePct: number;
}

export const EMEA_HULL_EXCESS_FIELDS = ['excessNo', 'hullRef', 'cancelledFlag', 'grossAmount', 'settlementDate', 'insuredName', 'vesselName', 'countryCode', 'ratePct'] as const;

/** Emea hull excess reverses for the nightly close. */
export function isEmeaHullExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess re-rates ahead of the audit cut-off. */
export function isEmeaHullExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull excess approves for the claims handler queue. */
export function isEmeaHullExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull excess re-rates when the surveyor report arrives. */
export function isEmeaHullExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull excess reconciles before it reaches the ledger. */
export function isEmeaHullExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess screens ahead of the audit cut-off. */
export function isEmeaHullExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess reverses for the claims handler queue. */
export function isEmeaHullExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess flags when the vessel changes flag. */
export function isEmeaHullExcessWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess recalculates once the treaty year rolls over. */
export function isEmeaHullExcessWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess validates for the quarter-end accrual. */
export function isEmeaHullExcessWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess re-rates when the surveyor report arrives. */
export function isEmeaHullExcessWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess loads for the claims handler queue. */
export function isEmeaHullExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess reconciles when the vessel changes flag. */
export function isEmeaHullExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

