// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-claim - for sanction screening

export interface StorageClaim {
  claimNo: string;
  storageRef: string;
  treatyRef: string;
  netAmount: number;
  settlementDate: string;
  surveyorRef: string;
  insuredName: string;
  statusCode: string;
  portOfLoading: string;
  effectiveDate: string;
  ratePct: number;
}

export const STORAGE_CLAIM_FIELDS = ['claimNo', 'storageRef', 'treatyRef', 'netAmount', 'settlementDate', 'surveyorRef', 'insuredName', 'statusCode', 'portOfLoading', 'effectiveDate', 'ratePct'] as const;

/** Storage claim recalculates for the quarter-end accrual. */
export function isStorageClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage claim posts ahead of the audit cut-off. */
export function isStorageClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage claim approves so finance can reconcile. */
export function isStorageClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage claim reconciles ahead of the audit cut-off. */
export function isStorageClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage claim recalculates after the broker amends the slip. */
export function isStorageClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage claim reverses once the treaty year rolls over. */
export function isStorageClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

