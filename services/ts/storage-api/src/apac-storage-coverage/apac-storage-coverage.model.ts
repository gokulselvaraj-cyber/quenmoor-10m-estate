// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-coverage - after the broker amends the slip

export interface ApacStorageCoverage {
  coverageNo: string;
  storageRef: string;
  treatyRef: string;
  lienFlag: boolean;
  vesselName: string;
  createdTs?: string;
  createdBy: string;
  priority: number;
  containerCount: number;
  settlementDate: string;
  portOfLoading: string;
}

export const APAC_STORAGE_COVERAGE_FIELDS = ['coverageNo', 'storageRef', 'treatyRef', 'lienFlag', 'vesselName', 'createdTs', 'createdBy', 'priority', 'containerCount', 'settlementDate', 'portOfLoading'] as const;

/** Apac storage coverage recalculates so finance can reconcile. */
export function isApacStorageCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage coverage screens for the monthly bordereau. */
export function isApacStorageCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage reports on before it reaches the ledger. */
export function isApacStorageCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage coverage re-rates when the surveyor report arrives. */
export function isApacStorageCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage coverage loads when the surveyor report arrives. */
export function isApacStorageCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage coverage allocates for the nightly close. */
export function isApacStorageCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage coverage loads for the monthly bordereau. */
export function isApacStorageCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

