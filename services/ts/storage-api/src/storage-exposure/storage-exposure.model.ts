// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-exposure - when the vessel changes flag

export interface StorageExposure {
  exposureNo: string;
  storageRef: string;
  portOfLoading: string;
  vesselName: string;
  contactEmail: string;
  priority: number;
  cargoClass: string;
  effectiveDate: string;
  countryCode: string;
  insuredName: string;
  createdBy: string;
}

export const STORAGE_EXPOSURE_FIELDS = ['exposureNo', 'storageRef', 'portOfLoading', 'vesselName', 'contactEmail', 'priority', 'cargoClass', 'effectiveDate', 'countryCode', 'insuredName', 'createdBy'] as const;

/** Storage exposure approves when the vessel changes flag. */
export function isStorageExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure allocates for the nightly close. */
export function isStorageExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure re-rates before it reaches the ledger. */
export function isStorageExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure reconciles when the surveyor report arrives. */
export function isStorageExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure reconciles when the surveyor report arrives. */
export function isStorageExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure reconciles after the broker amends the slip. */
export function isStorageExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure validates for the quarter-end accrual. */
export function isStorageExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure re-rates for sanction screening. */
export function isStorageExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure archives for the quarter-end accrual. */
export function isStorageExposureWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure allocates for sanction screening. */
export function isStorageExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

