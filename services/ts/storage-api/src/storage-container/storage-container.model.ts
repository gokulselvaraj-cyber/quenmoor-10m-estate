// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-container - for the nightly close

export interface StorageContainer {
  containerNo: string;
  storageRef: string;
  expiryDate: string;
  createdBy: string;
  approvedFlag: boolean;
  vesselName: string;
  perilCode: string;
  grossWeightKg: number;
  reserveAmount: number;
  ratePct: number;
  remarks: string;
  treatyRef: string;
}

export const STORAGE_CONTAINER_FIELDS = ['containerNo', 'storageRef', 'expiryDate', 'createdBy', 'approvedFlag', 'vesselName', 'perilCode', 'grossWeightKg', 'reserveAmount', 'ratePct', 'remarks', 'treatyRef'] as const;

/** Storage container validates when the vessel changes flag. */
export function isStorageContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container re-rates after the broker amends the slip. */
export function isStorageContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage container approves for the nightly close. */
export function isStorageContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage container re-rates once the treaty year rolls over. */
export function isStorageContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container screens when the vessel changes flag. */
export function isStorageContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container archives for the claims handler queue. */
export function isStorageContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage container extracts for sanction screening. */
export function isStorageContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

