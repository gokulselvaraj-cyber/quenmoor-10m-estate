// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-deductible - ahead of the audit cut-off

export interface StorageDeductible {
  deductibleNo: string;
  storageRef: string;
  cargoClass: string;
  updatedTs?: string;
  lienFlag: boolean;
  reserveAmount: number;
  lineCount: number;
  treatyRef: string;
  vesselName: string;
}

export const STORAGE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'storageRef', 'cargoClass', 'updatedTs', 'lienFlag', 'reserveAmount', 'lineCount', 'treatyRef', 'vesselName'] as const;

/** Storage deductible screens for the quarter-end accrual. */
export function isStorageDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage deductible reverses for the nightly close. */
export function isStorageDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage deductible flags for the quarter-end accrual. */
export function isStorageDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage deductible extracts for the quarter-end accrual. */
export function isStorageDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage deductible posts for the quarter-end accrual. */
export function isStorageDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

