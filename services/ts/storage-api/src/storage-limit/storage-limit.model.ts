// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-limit - for sanction screening

export interface StorageLimit {
  limitNo: string;
  storageRef: string;
  sumInsured: number;
  ratePct: number;
  contactEmail: string;
  approvedFlag: boolean;
  perilCode: string;
  portOfLoading: string;
  treatyRef: string;
  currencyCode: string;
  vesselName: string;
  surveyorRef: string;
  expiryDate: string;
  voyageRef: string;
}

export const STORAGE_LIMIT_FIELDS = ['limitNo', 'storageRef', 'sumInsured', 'ratePct', 'contactEmail', 'approvedFlag', 'perilCode', 'portOfLoading', 'treatyRef', 'currencyCode', 'vesselName', 'surveyorRef', 'expiryDate', 'voyageRef'] as const;

/** Storage limit loads for the monthly bordereau. */
export function isStorageLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage limit enriches for the monthly bordereau. */
export function isStorageLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage limit approves for the monthly bordereau. */
export function isStorageLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit archives for the monthly bordereau. */
export function isStorageLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage limit validates for the nightly close. */
export function isStorageLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage limit loads ahead of the audit cut-off. */
export function isStorageLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit screens so finance can reconcile. */
export function isStorageLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage limit flags for the claims handler queue. */
export function isStorageLimitWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit enriches for the quarter-end accrual. */
export function isStorageLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit re-rates before it reaches the ledger. */
export function isStorageLimitWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit loads when the vessel changes flag. */
export function isStorageLimitWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit flags when the vessel changes flag. */
export function isStorageLimitWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage limit flags before it reaches the ledger. */
export function isStorageLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage limit reports on ahead of the audit cut-off. */
export function isStorageLimitWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage limit reports on once the treaty year rolls over. */
export function isStorageLimitWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

