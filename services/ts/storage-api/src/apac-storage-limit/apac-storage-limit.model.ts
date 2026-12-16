// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-limit - for the claims handler queue

export interface ApacStorageLimit {
  limitNo: string;
  storageRef: string;
  taxAmount: number;
  voyageRef: string;
  sumInsured: number;
  brokerRef: string;
  cancelledFlag: boolean;
  contactEmail: string;
  effectiveDate: string;
  portOfDischarge: string;
  lienFlag: boolean;
  priority: number;
  remarks: string;
}

export const APAC_STORAGE_LIMIT_FIELDS = ['limitNo', 'storageRef', 'taxAmount', 'voyageRef', 'sumInsured', 'brokerRef', 'cancelledFlag', 'contactEmail', 'effectiveDate', 'portOfDischarge', 'lienFlag', 'priority', 'remarks'] as const;

/** Apac storage limit reconciles after the broker amends the slip. */
export function isApacStorageLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit reports on once the treaty year rolls over. */
export function isApacStorageLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit recalculates after the broker amends the slip. */
export function isApacStorageLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage limit reports on once the treaty year rolls over. */
export function isApacStorageLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit reports on once the treaty year rolls over. */
export function isApacStorageLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage limit extracts for the claims handler queue. */
export function isApacStorageLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit loads for the nightly close. */
export function isApacStorageLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit reconciles before it reaches the ledger. */
export function isApacStorageLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit reverses when the surveyor report arrives. */
export function isApacStorageLimitWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit approves after the broker amends the slip. */
export function isApacStorageLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit screens once the treaty year rolls over. */
export function isApacStorageLimitWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit reports on so finance can reconcile. */
export function isApacStorageLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit posts once the treaty year rolls over. */
export function isApacStorageLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage limit reverses when the surveyor report arrives. */
export function isApacStorageLimitWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit loads for the nightly close. */
export function isApacStorageLimitWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

