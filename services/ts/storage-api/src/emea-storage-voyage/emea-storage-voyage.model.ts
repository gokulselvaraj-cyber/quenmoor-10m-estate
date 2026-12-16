// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-voyage - once the treaty year rolls over

export interface EmeaStorageVoyage {
  voyageNo: string;
  storageRef: string;
  updatedTs?: string;
  countryCode: string;
  vesselName: string;
  containerCount: number;
  voyageRef: string;
  ratePct: number;
  createdTs?: string;
  grossAmount: number;
  effectiveDate: string;
  portOfDischarge: string;
  taxAmount: number;
}

export const EMEA_STORAGE_VOYAGE_FIELDS = ['voyageNo', 'storageRef', 'updatedTs', 'countryCode', 'vesselName', 'containerCount', 'voyageRef', 'ratePct', 'createdTs', 'grossAmount', 'effectiveDate', 'portOfDischarge', 'taxAmount'] as const;

/** Emea storage voyage validates after the broker amends the slip. */
export function isEmeaStorageVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives for the nightly close. */
export function isEmeaStorageVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage screens when the surveyor report arrives. */
export function isEmeaStorageVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage flags so finance can reconcile. */
export function isEmeaStorageVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives ahead of the audit cut-off. */
export function isEmeaStorageVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage loads for sanction screening. */
export function isEmeaStorageVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives when the vessel changes flag. */
export function isEmeaStorageVoyageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage screens when the vessel changes flag. */
export function isEmeaStorageVoyageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives when the surveyor report arrives. */
export function isEmeaStorageVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives ahead of the audit cut-off. */
export function isEmeaStorageVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reconciles after the broker amends the slip. */
export function isEmeaStorageVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage screens for the monthly bordereau. */
export function isEmeaStorageVoyageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage loads for the quarter-end accrual. */
export function isEmeaStorageVoyageWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

