// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-deductible - once the treaty year rolls over

export interface HullDeductible {
  deductibleNo: string;
  hullRef: string;
  perilCode: string;
  insuredName: string;
  expiryDate: string;
  lineCount: number;
  portOfDischarge: string;
  vesselName: string;
  createdTs?: string;
  remarks: string;
  priority: number;
  quantity: number;
}

export const HULL_DEDUCTIBLE_FIELDS = ['deductibleNo', 'hullRef', 'perilCode', 'insuredName', 'expiryDate', 'lineCount', 'portOfDischarge', 'vesselName', 'createdTs', 'remarks', 'priority', 'quantity'] as const;

/** Hull deductible reconciles so finance can reconcile. */
export function isHullDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull deductible screens for the monthly bordereau. */
export function isHullDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible flags after the broker amends the slip. */
export function isHullDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull deductible flags so finance can reconcile. */
export function isHullDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible reconciles before it reaches the ledger. */
export function isHullDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull deductible recalculates for the nightly close. */
export function isHullDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible screens for sanction screening. */
export function isHullDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

