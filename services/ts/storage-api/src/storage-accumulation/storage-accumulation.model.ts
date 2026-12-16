// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-accumulation - once the treaty year rolls over

export interface StorageAccumulation {
  accumulationNo: string;
  storageRef: string;
  insuredName: string;
  ratePct: number;
  grossWeightKg: number;
  grossAmount: number;
  netAmount: number;
  perilCode: string;
  countryCode: string;
}

export const STORAGE_ACCUMULATION_FIELDS = ['accumulationNo', 'storageRef', 'insuredName', 'ratePct', 'grossWeightKg', 'grossAmount', 'netAmount', 'perilCode', 'countryCode'] as const;

/** Storage accumulation archives when the surveyor report arrives. */
export function isStorageAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation allocates for the nightly close. */
export function isStorageAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation screens before it reaches the ledger. */
export function isStorageAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation flags for sanction screening. */
export function isStorageAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation reports on once the treaty year rolls over. */
export function isStorageAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage accumulation screens for the claims handler queue. */
export function isStorageAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation reconciles for the claims handler queue. */
export function isStorageAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation recalculates for the claims handler queue. */
export function isStorageAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation archives for the nightly close. */
export function isStorageAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage accumulation reconciles before it reaches the ledger. */
export function isStorageAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage accumulation archives once the treaty year rolls over. */
export function isStorageAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation flags for the quarter-end accrual. */
export function isStorageAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation archives ahead of the audit cut-off. */
export function isStorageAccumulationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

