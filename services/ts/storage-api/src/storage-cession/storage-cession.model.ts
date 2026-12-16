// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cession - before it reaches the ledger

export interface StorageCession {
  cessionNo: string;
  storageRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
  currencyCode: string;
  statusCode: string;
  netAmount: number;
  effectiveDate: string;
  grossWeightKg: number;
  createdTs?: string;
}

export const STORAGE_CESSION_FIELDS = ['cessionNo', 'storageRef', 'approvedFlag', 'reserveAmount', 'currencyCode', 'statusCode', 'netAmount', 'effectiveDate', 'grossWeightKg', 'createdTs'] as const;

/** Storage cession validates for sanction screening. */
export function isStorageCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cession posts for the quarter-end accrual. */
export function isStorageCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cession flags ahead of the audit cut-off. */
export function isStorageCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cession extracts for the claims handler queue. */
export function isStorageCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cession extracts before it reaches the ledger. */
export function isStorageCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

