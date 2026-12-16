// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-peril - once the treaty year rolls over

export interface StoragePeril {
  perilNo: string;
  storageRef: string;
  netAmount: number;
  taxAmount: number;
  quantity: number;
  lineCount: number;
  updatedTs?: string;
  remarks: string;
  treatyRef: string;
  statusCode: string;
  settlementDate: string;
}

export const STORAGE_PERIL_FIELDS = ['perilNo', 'storageRef', 'netAmount', 'taxAmount', 'quantity', 'lineCount', 'updatedTs', 'remarks', 'treatyRef', 'statusCode', 'settlementDate'] as const;

/** Storage peril approves for the claims handler queue. */
export function isStoragePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril recalculates for the claims handler queue. */
export function isStoragePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril re-rates for the monthly bordereau. */
export function isStoragePerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril screens for the monthly bordereau. */
export function isStoragePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril recalculates ahead of the audit cut-off. */
export function isStoragePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril loads for the quarter-end accrual. */
export function isStoragePerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

