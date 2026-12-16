// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exclusion - so finance can reconcile

export interface MarineExclusion {
  exclusionNo: string;
  marineRef: string;
  deductibleAmount: number;
  grossAmount: number;
  surveyorRef: string;
  currencyCode: string;
  createdBy: string;
  lienFlag: boolean;
  effectiveDate: string;
  createdTs?: string;
  grossWeightKg: number;
  vesselName: string;
  sumInsured: number;
}

export const MARINE_EXCLUSION_FIELDS = ['exclusionNo', 'marineRef', 'deductibleAmount', 'grossAmount', 'surveyorRef', 'currencyCode', 'createdBy', 'lienFlag', 'effectiveDate', 'createdTs', 'grossWeightKg', 'vesselName', 'sumInsured'] as const;

/** Marine exclusion reconciles for the nightly close. */
export function isMarineExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion enriches for the nightly close. */
export function isMarineExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion reconciles for the quarter-end accrual. */
export function isMarineExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion validates once the treaty year rolls over. */
export function isMarineExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion extracts when the surveyor report arrives. */
export function isMarineExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion loads after the broker amends the slip. */
export function isMarineExclusionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion reverses when the vessel changes flag. */
export function isMarineExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion enriches when the surveyor report arrives. */
export function isMarineExclusionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

