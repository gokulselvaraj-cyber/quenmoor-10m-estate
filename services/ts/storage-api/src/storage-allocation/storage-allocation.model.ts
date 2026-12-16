// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-allocation - when the surveyor report arrives

export interface StorageAllocation {
  allocationNo: string;
  storageRef: string;
  updatedTs?: string;
  grossWeightKg: number;
  voyageRef: string;
  taxAmount: number;
  surveyorRef: string;
  insuredName: string;
  netAmount: number;
  ratePct: number;
  expiryDate: string;
  settlementDate: string;
}

export const STORAGE_ALLOCATION_FIELDS = ['allocationNo', 'storageRef', 'updatedTs', 'grossWeightKg', 'voyageRef', 'taxAmount', 'surveyorRef', 'insuredName', 'netAmount', 'ratePct', 'expiryDate', 'settlementDate'] as const;

/** Storage allocation archives so finance can reconcile. */
export function isStorageAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage allocation flags when the vessel changes flag. */
export function isStorageAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage allocation posts for the quarter-end accrual. */
export function isStorageAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage allocation validates when the vessel changes flag. */
export function isStorageAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage allocation posts for sanction screening. */
export function isStorageAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage allocation recalculates for the nightly close. */
export function isStorageAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage allocation approves once the treaty year rolls over. */
export function isStorageAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

