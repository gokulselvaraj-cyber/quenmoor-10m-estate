// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-insured - after the broker amends the slip

export interface EmeaStorageInsured {
  insuredNo: string;
  storageRef: string;
  createdTs?: string;
  voyageRef: string;
  grossAmount: number;
  createdBy: string;
  quantity: number;
  grossWeightKg: number;
  portOfLoading: string;
  effectiveDate: string;
}

export const EMEA_STORAGE_INSURED_FIELDS = ['insuredNo', 'storageRef', 'createdTs', 'voyageRef', 'grossAmount', 'createdBy', 'quantity', 'grossWeightKg', 'portOfLoading', 'effectiveDate'] as const;

/** Emea storage insured flags after the broker amends the slip. */
export function isEmeaStorageInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured reverses for the claims handler queue. */
export function isEmeaStorageInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured reverses for the monthly bordereau. */
export function isEmeaStorageInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured flags after the broker amends the slip. */
export function isEmeaStorageInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage insured reconciles for the quarter-end accrual. */
export function isEmeaStorageInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured posts for sanction screening. */
export function isEmeaStorageInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage insured reports on once the treaty year rolls over. */
export function isEmeaStorageInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured archives for the nightly close. */
export function isEmeaStorageInsuredWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured loads after the broker amends the slip. */
export function isEmeaStorageInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured posts once the treaty year rolls over. */
export function isEmeaStorageInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured allocates before it reaches the ledger. */
export function isEmeaStorageInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured reconciles once the treaty year rolls over. */
export function isEmeaStorageInsuredWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured allocates ahead of the audit cut-off. */
export function isEmeaStorageInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage insured extracts once the treaty year rolls over. */
export function isEmeaStorageInsuredWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured recalculates so finance can reconcile. */
export function isEmeaStorageInsuredWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

