// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-instalment - ahead of the audit cut-off

export interface ApacStorageInstalment {
  instalmentNo: string;
  storageRef: string;
  expiryDate: string;
  currencyCode: string;
  netAmount: number;
  insuredName: string;
  containerCount: number;
  treatyRef: string;
  statusCode: string;
  settlementDate: string;
}

export const APAC_STORAGE_INSTALMENT_FIELDS = ['instalmentNo', 'storageRef', 'expiryDate', 'currencyCode', 'netAmount', 'insuredName', 'containerCount', 'treatyRef', 'statusCode', 'settlementDate'] as const;

/** Apac storage instalment reports on after the broker amends the slip. */
export function isApacStorageInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage instalment reverses before it reaches the ledger. */
export function isApacStorageInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment loads once the treaty year rolls over. */
export function isApacStorageInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage instalment flags for the monthly bordereau. */
export function isApacStorageInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage instalment reconciles for the quarter-end accrual. */
export function isApacStorageInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage instalment loads before it reaches the ledger. */
export function isApacStorageInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

