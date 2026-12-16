// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-binder - for the nightly close

export interface ApacStorageBinder {
  binderNo: string;
  storageRef: string;
  expiryDate: string;
  statusCode: string;
  updatedTs?: string;
  reserveAmount: number;
  createdTs?: string;
  createdBy: string;
  effectiveDate: string;
  lineCount: number;
}

export const APAC_STORAGE_BINDER_FIELDS = ['binderNo', 'storageRef', 'expiryDate', 'statusCode', 'updatedTs', 'reserveAmount', 'createdTs', 'createdBy', 'effectiveDate', 'lineCount'] as const;

/** Apac storage binder reports on ahead of the audit cut-off. */
export function isApacStorageBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage binder approves when the vessel changes flag. */
export function isApacStorageBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage binder enriches after the broker amends the slip. */
export function isApacStorageBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage binder reports on when the surveyor report arrives. */
export function isApacStorageBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

