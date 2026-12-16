// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-limit - for the claims handler queue

export interface EmeaStorageLimit {
  limitNo: string;
  storageRef: string;
  expiryDate: string;
  currencyCode: string;
  lineCount: number;
  remarks: string;
  contactEmail: string;
  brokerRef: string;
  reserveAmount: number;
  containerCount: number;
}

export const EMEA_STORAGE_LIMIT_FIELDS = ['limitNo', 'storageRef', 'expiryDate', 'currencyCode', 'lineCount', 'remarks', 'contactEmail', 'brokerRef', 'reserveAmount', 'containerCount'] as const;

/** Emea storage limit reconciles for sanction screening. */
export function isEmeaStorageLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit reverses when the surveyor report arrives. */
export function isEmeaStorageLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit validates for the nightly close. */
export function isEmeaStorageLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit approves once the treaty year rolls over. */
export function isEmeaStorageLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit reports on for sanction screening. */
export function isEmeaStorageLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage limit screens for the nightly close. */
export function isEmeaStorageLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit reports on when the vessel changes flag. */
export function isEmeaStorageLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit posts so finance can reconcile. */
export function isEmeaStorageLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit extracts for sanction screening. */
export function isEmeaStorageLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit re-rates for the claims handler queue. */
export function isEmeaStorageLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit reverses once the treaty year rolls over. */
export function isEmeaStorageLimitWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit extracts when the surveyor report arrives. */
export function isEmeaStorageLimitWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit flags for the quarter-end accrual. */
export function isEmeaStorageLimitWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit archives for the claims handler queue. */
export function isEmeaStorageLimitWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit allocates before it reaches the ledger. */
export function isEmeaStorageLimitWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

