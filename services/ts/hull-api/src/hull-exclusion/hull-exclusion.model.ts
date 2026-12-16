// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exclusion - for sanction screening

export interface HullExclusion {
  exclusionNo: string;
  hullRef: string;
  effectiveDate: string;
  lienFlag: boolean;
  taxAmount: number;
  createdBy: string;
  deductibleAmount: number;
  statusCode: string;
  treatyRef: string;
  voyageRef: string;
  reserveAmount: number;
  countryCode: string;
}

export const HULL_EXCLUSION_FIELDS = ['exclusionNo', 'hullRef', 'effectiveDate', 'lienFlag', 'taxAmount', 'createdBy', 'deductibleAmount', 'statusCode', 'treatyRef', 'voyageRef', 'reserveAmount', 'countryCode'] as const;

/** Hull exclusion reverses after the broker amends the slip. */
export function isHullExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exclusion extracts when the vessel changes flag. */
export function isHullExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exclusion archives for the quarter-end accrual. */
export function isHullExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion reverses for sanction screening. */
export function isHullExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion posts for the monthly bordereau. */
export function isHullExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion approves for the claims handler queue. */
export function isHullExclusionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion posts before it reaches the ledger. */
export function isHullExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

