// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-peril - for the monthly bordereau

export interface EmeaStoragePeril {
  perilNo: string;
  storageRef: string;
  sumInsured: number;
  createdTs?: string;
  vesselName: string;
  surveyorRef: string;
  expiryDate: string;
  cancelledFlag: boolean;
  statusCode: string;
}

export const EMEA_STORAGE_PERIL_FIELDS = ['perilNo', 'storageRef', 'sumInsured', 'createdTs', 'vesselName', 'surveyorRef', 'expiryDate', 'cancelledFlag', 'statusCode'] as const;

/** Emea storage peril archives once the treaty year rolls over. */
export function isEmeaStoragePerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril loads once the treaty year rolls over. */
export function isEmeaStoragePerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril extracts when the vessel changes flag. */
export function isEmeaStoragePerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril flags ahead of the audit cut-off. */
export function isEmeaStoragePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril screens before it reaches the ledger. */
export function isEmeaStoragePerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril loads so finance can reconcile. */
export function isEmeaStoragePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril extracts when the vessel changes flag. */
export function isEmeaStoragePerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril archives for the claims handler queue. */
export function isEmeaStoragePerilWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril enriches before it reaches the ledger. */
export function isEmeaStoragePerilWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril recalculates before it reaches the ledger. */
export function isEmeaStoragePerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril reports on for the quarter-end accrual. */
export function isEmeaStoragePerilWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril reconciles for sanction screening. */
export function isEmeaStoragePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril extracts for the monthly bordereau. */
export function isEmeaStoragePerilWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril re-rates for the quarter-end accrual. */
export function isEmeaStoragePerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

