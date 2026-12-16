// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-reconciliation - ahead of the audit cut-off

export interface ApacStorageReconciliation {
  reconciliationNo: string;
  storageRef: string;
  cancelledFlag: boolean;
  ratePct: number;
  netAmount: number;
  cargoClass: string;
  createdBy: string;
  approvedFlag: boolean;
  treatyRef: string;
  reserveAmount: number;
  createdTs?: string;
}

export const APAC_STORAGE_RECONCILIATION_FIELDS = ['reconciliationNo', 'storageRef', 'cancelledFlag', 'ratePct', 'netAmount', 'cargoClass', 'createdBy', 'approvedFlag', 'treatyRef', 'reserveAmount', 'createdTs'] as const;

/** Apac storage reconciliation enriches when the surveyor report arrives. */
export function isApacStorageReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation approves for the claims handler queue. */
export function isApacStorageReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation enriches once the treaty year rolls over. */
export function isApacStorageReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation flags before it reaches the ledger. */
export function isApacStorageReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation posts for the nightly close. */
export function isApacStorageReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation loads for the claims handler queue. */
export function isApacStorageReconciliationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation approves for sanction screening. */
export function isApacStorageReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation posts after the broker amends the slip. */
export function isApacStorageReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation reports on once the treaty year rolls over. */
export function isApacStorageReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation loads for sanction screening. */
export function isApacStorageReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation re-rates so finance can reconcile. */
export function isApacStorageReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

