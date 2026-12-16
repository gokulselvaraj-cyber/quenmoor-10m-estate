// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exclusion - so finance can reconcile

export interface LiabilityExclusion {
  exclusionNo: string;
  liabilityRef: string;
  ratePct: number;
  cancelledFlag: boolean;
  updatedTs?: string;
  settlementDate: string;
  portOfLoading: string;
  expiryDate: string;
  lineCount: number;
  cargoClass: string;
  treatyRef: string;
  reserveAmount: number;
  countryCode: string;
}

export const LIABILITY_EXCLUSION_FIELDS = ['exclusionNo', 'liabilityRef', 'ratePct', 'cancelledFlag', 'updatedTs', 'settlementDate', 'portOfLoading', 'expiryDate', 'lineCount', 'cargoClass', 'treatyRef', 'reserveAmount', 'countryCode'] as const;

/** Liability exclusion enriches for the quarter-end accrual. */
export function isLiabilityExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion re-rates when the surveyor report arrives. */
export function isLiabilityExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion reports on when the vessel changes flag. */
export function isLiabilityExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion reverses for sanction screening. */
export function isLiabilityExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion loads for sanction screening. */
export function isLiabilityExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

