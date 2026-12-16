// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exclusion - ahead of the audit cut-off

export interface OffshoreExclusion {
  exclusionNo: string;
  offshoreRef: string;
  createdBy: string;
  contactEmail: string;
  deductibleAmount: number;
  perilCode: string;
  insuredName: string;
  expiryDate: string;
  containerCount: number;
}

export const OFFSHORE_EXCLUSION_FIELDS = ['exclusionNo', 'offshoreRef', 'createdBy', 'contactEmail', 'deductibleAmount', 'perilCode', 'insuredName', 'expiryDate', 'containerCount'] as const;

/** Offshore exclusion re-rates ahead of the audit cut-off. */
export function isOffshoreExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion validates when the surveyor report arrives. */
export function isOffshoreExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion posts when the surveyor report arrives. */
export function isOffshoreExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exclusion flags for the nightly close. */
export function isOffshoreExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exclusion re-rates for the monthly bordereau. */
export function isOffshoreExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

