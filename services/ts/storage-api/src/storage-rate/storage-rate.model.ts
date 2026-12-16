// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-rate - before it reaches the ledger

export interface StorageRate {
  rateNo: string;
  storageRef: string;
  quantity: number;
  statusCode: string;
  approvedFlag: boolean;
  portOfLoading: string;
  deductibleAmount: number;
  effectiveDate: string;
  contactEmail: string;
  priority: number;
  portOfDischarge: string;
  vesselName: string;
}

export const STORAGE_RATE_FIELDS = ['rateNo', 'storageRef', 'quantity', 'statusCode', 'approvedFlag', 'portOfLoading', 'deductibleAmount', 'effectiveDate', 'contactEmail', 'priority', 'portOfDischarge', 'vesselName'] as const;

/** Storage rate re-rates for the monthly bordereau. */
export function isStorageRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate validates after the broker amends the slip. */
export function isStorageRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate approves once the treaty year rolls over. */
export function isStorageRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate reverses ahead of the audit cut-off. */
export function isStorageRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate allocates so finance can reconcile. */
export function isStorageRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage rate allocates once the treaty year rolls over. */
export function isStorageRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

