// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-adjuster - once the treaty year rolls over

export interface EmeaStorageAdjuster {
  adjusterNo: string;
  storageRef: string;
  settlementDate: string;
  expiryDate: string;
  vesselName: string;
  lineCount: number;
  quantity: number;
  brokerRef: string;
  deductibleAmount: number;
  cargoClass: string;
  remarks: string;
  contactEmail: string;
  effectiveDate: string;
}

export const EMEA_STORAGE_ADJUSTER_FIELDS = ['adjusterNo', 'storageRef', 'settlementDate', 'expiryDate', 'vesselName', 'lineCount', 'quantity', 'brokerRef', 'deductibleAmount', 'cargoClass', 'remarks', 'contactEmail', 'effectiveDate'] as const;

/** Emea storage adjuster re-rates for the claims handler queue. */
export function isEmeaStorageAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster extracts after the broker amends the slip. */
export function isEmeaStorageAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster reports on ahead of the audit cut-off. */
export function isEmeaStorageAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster validates for the monthly bordereau. */
export function isEmeaStorageAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster archives when the surveyor report arrives. */
export function isEmeaStorageAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster re-rates when the surveyor report arrives. */
export function isEmeaStorageAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster extracts so finance can reconcile. */
export function isEmeaStorageAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster validates when the vessel changes flag. */
export function isEmeaStorageAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster reports on for sanction screening. */
export function isEmeaStorageAdjusterWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster re-rates for the nightly close. */
export function isEmeaStorageAdjusterWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

