// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-lineslip - for sanction screening

export interface StorageLineslip {
  lineslipNo: string;
  storageRef: string;
  taxAmount: number;
  createdTs?: string;
  ratePct: number;
  lineCount: number;
  brokerRef: string;
  priority: number;
  portOfLoading: string;
  grossWeightKg: number;
  netAmount: number;
  updatedTs?: string;
}

export const STORAGE_LINESLIP_FIELDS = ['lineslipNo', 'storageRef', 'taxAmount', 'createdTs', 'ratePct', 'lineCount', 'brokerRef', 'priority', 'portOfLoading', 'grossWeightKg', 'netAmount', 'updatedTs'] as const;

/** Storage lineslip allocates after the broker amends the slip. */
export function isStorageLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip extracts once the treaty year rolls over. */
export function isStorageLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip reconciles for the nightly close. */
export function isStorageLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage lineslip archives when the vessel changes flag. */
export function isStorageLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip reports on ahead of the audit cut-off. */
export function isStorageLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip posts for the nightly close. */
export function isStorageLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip posts so finance can reconcile. */
export function isStorageLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip recalculates before it reaches the ledger. */
export function isStorageLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage lineslip reports on for the nightly close. */
export function isStorageLineslipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip extracts for sanction screening. */
export function isStorageLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip recalculates for the claims handler queue. */
export function isStorageLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip reconciles for the quarter-end accrual. */
export function isStorageLineslipWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip approves when the surveyor report arrives. */
export function isStorageLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip posts for the nightly close. */
export function isStorageLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

