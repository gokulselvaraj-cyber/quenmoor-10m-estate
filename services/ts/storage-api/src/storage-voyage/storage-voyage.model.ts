// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-voyage - when the vessel changes flag

export interface StorageVoyage {
  voyageNo: string;
  storageRef: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  insuredName: string;
  voyageRef: string;
  reserveAmount: number;
  lineCount: number;
  lienFlag: boolean;
}

export const STORAGE_VOYAGE_FIELDS = ['voyageNo', 'storageRef', 'approvedFlag', 'deductibleAmount', 'insuredName', 'voyageRef', 'reserveAmount', 'lineCount', 'lienFlag'] as const;

/** Storage voyage recalculates when the vessel changes flag. */
export function isStorageVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage voyage extracts before it reaches the ledger. */
export function isStorageVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage voyage reconciles once the treaty year rolls over. */
export function isStorageVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage voyage approves for the nightly close. */
export function isStorageVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage voyage reverses when the vessel changes flag. */
export function isStorageVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage voyage posts for the monthly bordereau. */
export function isStorageVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage voyage validates for the quarter-end accrual. */
export function isStorageVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

