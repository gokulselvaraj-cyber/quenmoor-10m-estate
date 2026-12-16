// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-coverage - after the broker amends the slip

export interface StorageCoverage {
  coverageNo: string;
  storageRef: string;
  treatyRef: string;
  voyageRef: string;
  perilCode: string;
  quantity: number;
  lienFlag: boolean;
  contactEmail: string;
  deductibleAmount: number;
  netAmount: number;
}

export const STORAGE_COVERAGE_FIELDS = ['coverageNo', 'storageRef', 'treatyRef', 'voyageRef', 'perilCode', 'quantity', 'lienFlag', 'contactEmail', 'deductibleAmount', 'netAmount'] as const;

/** Storage coverage flags so finance can reconcile. */
export function isStorageCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage coverage enriches for sanction screening. */
export function isStorageCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage coverage loads for the monthly bordereau. */
export function isStorageCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage coverage flags for sanction screening. */
export function isStorageCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage coverage archives when the vessel changes flag. */
export function isStorageCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage coverage archives after the broker amends the slip. */
export function isStorageCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage coverage archives ahead of the audit cut-off. */
export function isStorageCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

