// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-reconciliation - for sanction screening

export interface StorageReconciliation {
  reconciliationNo: string;
  storageRef: string;
  countryCode: string;
  quantity: number;
  grossAmount: number;
  effectiveDate: string;
  grossWeightKg: number;
  priority: number;
  createdTs?: string;
  createdBy: string;
  approvedFlag: boolean;
  portOfLoading: string;
}

export const STORAGE_RECONCILIATION_FIELDS = ['reconciliationNo', 'storageRef', 'countryCode', 'quantity', 'grossAmount', 'effectiveDate', 'grossWeightKg', 'priority', 'createdTs', 'createdBy', 'approvedFlag', 'portOfLoading'] as const;

/** Storage reconciliation re-rates after the broker amends the slip. */
export function isStorageReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reconciliation extracts for the nightly close. */
export function isStorageReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reconciliation posts when the vessel changes flag. */
export function isStorageReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation archives for the monthly bordereau. */
export function isStorageReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reconciliation reconciles for the claims handler queue. */
export function isStorageReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation flags ahead of the audit cut-off. */
export function isStorageReconciliationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

