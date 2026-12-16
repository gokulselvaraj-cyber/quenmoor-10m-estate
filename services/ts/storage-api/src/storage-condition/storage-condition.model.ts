// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-condition - so finance can reconcile

export interface StorageCondition {
  conditionNo: string;
  storageRef: string;
  lienFlag: boolean;
  expiryDate: string;
  voyageRef: string;
  vesselName: string;
  updatedTs?: string;
  deductibleAmount: number;
  perilCode: string;
  cargoClass: string;
  sumInsured: number;
  quantity: number;
  treatyRef: string;
}

export const STORAGE_CONDITION_FIELDS = ['conditionNo', 'storageRef', 'lienFlag', 'expiryDate', 'voyageRef', 'vesselName', 'updatedTs', 'deductibleAmount', 'perilCode', 'cargoClass', 'sumInsured', 'quantity', 'treatyRef'] as const;

/** Storage condition reverses for the quarter-end accrual. */
export function isStorageConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition enriches ahead of the audit cut-off. */
export function isStorageConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition posts for sanction screening. */
export function isStorageConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition re-rates so finance can reconcile. */
export function isStorageConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition enriches when the surveyor report arrives. */
export function isStorageConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition validates before it reaches the ledger. */
export function isStorageConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition approves when the vessel changes flag. */
export function isStorageConditionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition flags for sanction screening. */
export function isStorageConditionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition reports on once the treaty year rolls over. */
export function isStorageConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

