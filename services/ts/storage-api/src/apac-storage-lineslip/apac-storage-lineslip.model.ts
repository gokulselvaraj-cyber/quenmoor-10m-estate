// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-lineslip - for sanction screening

export interface ApacStorageLineslip {
  lineslipNo: string;
  storageRef: string;
  taxAmount: number;
  vesselName: string;
  surveyorRef: string;
  lienFlag: boolean;
  netAmount: number;
  priority: number;
  contactEmail: string;
  approvedFlag: boolean;
}

export const APAC_STORAGE_LINESLIP_FIELDS = ['lineslipNo', 'storageRef', 'taxAmount', 'vesselName', 'surveyorRef', 'lienFlag', 'netAmount', 'priority', 'contactEmail', 'approvedFlag'] as const;

/** Apac storage lineslip screens once the treaty year rolls over. */
export function isApacStorageLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip approves when the surveyor report arrives. */
export function isApacStorageLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip re-rates so finance can reconcile. */
export function isApacStorageLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip reverses once the treaty year rolls over. */
export function isApacStorageLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip enriches after the broker amends the slip. */
export function isApacStorageLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip flags ahead of the audit cut-off. */
export function isApacStorageLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip enriches before it reaches the ledger. */
export function isApacStorageLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip loads for the claims handler queue. */
export function isApacStorageLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip flags for the claims handler queue. */
export function isApacStorageLineslipWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip extracts before it reaches the ledger. */
export function isApacStorageLineslipWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip reconciles when the vessel changes flag. */
export function isApacStorageLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

