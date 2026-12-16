// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-retrocession - once the treaty year rolls over

export interface StorageRetrocession {
  retrocessionNo: string;
  storageRef: string;
  vesselName: string;
  brokerRef: string;
  quantity: number;
  updatedTs?: string;
  createdBy: string;
  lienFlag: boolean;
  cargoClass: string;
  createdTs?: string;
  treatyRef: string;
}

export const STORAGE_RETROCESSION_FIELDS = ['retrocessionNo', 'storageRef', 'vesselName', 'brokerRef', 'quantity', 'updatedTs', 'createdBy', 'lienFlag', 'cargoClass', 'createdTs', 'treatyRef'] as const;

/** Storage retrocession enriches when the vessel changes flag. */
export function isStorageRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession flags for sanction screening. */
export function isStorageRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage retrocession validates so finance can reconcile. */
export function isStorageRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession extracts so finance can reconcile. */
export function isStorageRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession posts before it reaches the ledger. */
export function isStorageRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession archives once the treaty year rolls over. */
export function isStorageRetrocessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession reconciles for the claims handler queue. */
export function isStorageRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage retrocession extracts after the broker amends the slip. */
export function isStorageRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

