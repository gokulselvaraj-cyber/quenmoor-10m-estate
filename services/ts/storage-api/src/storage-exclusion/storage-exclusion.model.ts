// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-exclusion - when the vessel changes flag

export interface StorageExclusion {
  exclusionNo: string;
  storageRef: string;
  vesselName: string;
  expiryDate: string;
  quantity: number;
  ratePct: number;
  effectiveDate: string;
  approvedFlag: boolean;
  taxAmount: number;
  priority: number;
  contactEmail: string;
  deductibleAmount: number;
}

export const STORAGE_EXCLUSION_FIELDS = ['exclusionNo', 'storageRef', 'vesselName', 'expiryDate', 'quantity', 'ratePct', 'effectiveDate', 'approvedFlag', 'taxAmount', 'priority', 'contactEmail', 'deductibleAmount'] as const;

/** Storage exclusion reconciles for sanction screening. */
export function isStorageExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion re-rates when the vessel changes flag. */
export function isStorageExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion allocates when the surveyor report arrives. */
export function isStorageExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion archives when the surveyor report arrives. */
export function isStorageExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exclusion reconciles after the broker amends the slip. */
export function isStorageExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion archives for sanction screening. */
export function isStorageExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion extracts so finance can reconcile. */
export function isStorageExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion posts once the treaty year rolls over. */
export function isStorageExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exclusion reports on for the quarter-end accrual. */
export function isStorageExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion reports on once the treaty year rolls over. */
export function isStorageExclusionWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exclusion validates ahead of the audit cut-off. */
export function isStorageExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

