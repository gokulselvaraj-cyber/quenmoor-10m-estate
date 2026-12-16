// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-exclusion - for sanction screening

export interface ApacFleetExclusion {
  exclusionNo: string;
  fleetRef: string;
  netAmount: number;
  currencyCode: string;
  grossAmount: number;
  lienFlag: boolean;
  portOfLoading: string;
  deductibleAmount: number;
  priority: number;
  vesselName: string;
}

export const APAC_FLEET_EXCLUSION_FIELDS = ['exclusionNo', 'fleetRef', 'netAmount', 'currencyCode', 'grossAmount', 'lienFlag', 'portOfLoading', 'deductibleAmount', 'priority', 'vesselName'] as const;

/** Apac fleet exclusion flags for the quarter-end accrual. */
export function isApacFleetExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion archives for the monthly bordereau. */
export function isApacFleetExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion posts so finance can reconcile. */
export function isApacFleetExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion recalculates for the monthly bordereau. */
export function isApacFleetExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion approves for the nightly close. */
export function isApacFleetExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion loads for the monthly bordereau. */
export function isApacFleetExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion re-rates for the claims handler queue. */
export function isApacFleetExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

