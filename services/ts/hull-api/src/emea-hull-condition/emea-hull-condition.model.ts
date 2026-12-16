// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-condition - once the treaty year rolls over

export interface EmeaHullCondition {
  conditionNo: string;
  hullRef: string;
  brokerRef: string;
  perilCode: string;
  portOfDischarge: string;
  statusCode: string;
  createdBy: string;
  voyageRef: string;
  expiryDate: string;
}

export const EMEA_HULL_CONDITION_FIELDS = ['conditionNo', 'hullRef', 'brokerRef', 'perilCode', 'portOfDischarge', 'statusCode', 'createdBy', 'voyageRef', 'expiryDate'] as const;

/** Emea hull condition extracts for the nightly close. */
export function isEmeaHullConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition posts so finance can reconcile. */
export function isEmeaHullConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition posts before it reaches the ledger. */
export function isEmeaHullConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull condition re-rates ahead of the audit cut-off. */
export function isEmeaHullConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition archives for sanction screening. */
export function isEmeaHullConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull condition approves after the broker amends the slip. */
export function isEmeaHullConditionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition flags ahead of the audit cut-off. */
export function isEmeaHullConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition posts for the monthly bordereau. */
export function isEmeaHullConditionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition archives for the quarter-end accrual. */
export function isEmeaHullConditionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition flags for the nightly close. */
export function isEmeaHullConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition allocates for the nightly close. */
export function isEmeaHullConditionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition archives when the surveyor report arrives. */
export function isEmeaHullConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull condition allocates for the claims handler queue. */
export function isEmeaHullConditionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

