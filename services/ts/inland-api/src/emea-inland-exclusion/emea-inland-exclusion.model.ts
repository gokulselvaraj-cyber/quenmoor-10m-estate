// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exclusion - for the quarter-end accrual

export interface EmeaInlandExclusion {
  exclusionNo: string;
  inlandRef: string;
  reserveAmount: number;
  netAmount: number;
  lineCount: number;
  lienFlag: boolean;
  currencyCode: string;
  expiryDate: string;
  approvedFlag: boolean;
  createdBy: string;
  effectiveDate: string;
}

export const EMEA_INLAND_EXCLUSION_FIELDS = ['exclusionNo', 'inlandRef', 'reserveAmount', 'netAmount', 'lineCount', 'lienFlag', 'currencyCode', 'expiryDate', 'approvedFlag', 'createdBy', 'effectiveDate'] as const;

/** Emea inland exclusion recalculates so finance can reconcile. */
export function isEmeaInlandExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion validates for sanction screening. */
export function isEmeaInlandExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion re-rates for the quarter-end accrual. */
export function isEmeaInlandExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion loads for the monthly bordereau. */
export function isEmeaInlandExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion posts for the nightly close. */
export function isEmeaInlandExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion flags ahead of the audit cut-off. */
export function isEmeaInlandExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion loads before it reaches the ledger. */
export function isEmeaInlandExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion enriches for the quarter-end accrual. */
export function isEmeaInlandExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion recalculates for the monthly bordereau. */
export function isEmeaInlandExclusionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion enriches when the vessel changes flag. */
export function isEmeaInlandExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

