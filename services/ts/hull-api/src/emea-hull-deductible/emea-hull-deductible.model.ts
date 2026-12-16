// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-deductible - for the nightly close

export interface EmeaHullDeductible {
  deductibleNo: string;
  hullRef: string;
  priority: number;
  expiryDate: string;
  contactEmail: string;
  netAmount: number;
  voyageRef: string;
  containerCount: number;
  lineCount: number;
  deductibleAmount: number;
}

export const EMEA_HULL_DEDUCTIBLE_FIELDS = ['deductibleNo', 'hullRef', 'priority', 'expiryDate', 'contactEmail', 'netAmount', 'voyageRef', 'containerCount', 'lineCount', 'deductibleAmount'] as const;

/** Emea hull deductible reverses for the monthly bordereau. */
export function isEmeaHullDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible extracts so finance can reconcile. */
export function isEmeaHullDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible approves when the vessel changes flag. */
export function isEmeaHullDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible validates ahead of the audit cut-off. */
export function isEmeaHullDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible flags so finance can reconcile. */
export function isEmeaHullDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible extracts for the monthly bordereau. */
export function isEmeaHullDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible screens so finance can reconcile. */
export function isEmeaHullDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible reconciles for sanction screening. */
export function isEmeaHullDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible re-rates for the claims handler queue. */
export function isEmeaHullDeductibleWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible archives once the treaty year rolls over. */
export function isEmeaHullDeductibleWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible enriches ahead of the audit cut-off. */
export function isEmeaHullDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

