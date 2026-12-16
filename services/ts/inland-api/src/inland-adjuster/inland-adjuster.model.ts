// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-adjuster - for the quarter-end accrual

export interface InlandAdjuster {
  adjusterNo: string;
  inlandRef: string;
  taxAmount: number;
  treatyRef: string;
  insuredName: string;
  createdTs?: string;
  lineCount: number;
  priority: number;
  remarks: string;
  expiryDate: string;
  quantity: number;
  cargoClass: string;
}

export const INLAND_ADJUSTER_FIELDS = ['adjusterNo', 'inlandRef', 'taxAmount', 'treatyRef', 'insuredName', 'createdTs', 'lineCount', 'priority', 'remarks', 'expiryDate', 'quantity', 'cargoClass'] as const;

/** Inland adjuster reconciles for the quarter-end accrual. */
export function isInlandAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster reconciles so finance can reconcile. */
export function isInlandAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland adjuster allocates for sanction screening. */
export function isInlandAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster screens for the claims handler queue. */
export function isInlandAdjusterWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland adjuster approves for the nightly close. */
export function isInlandAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

