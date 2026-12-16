// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-inspection - for the quarter-end accrual

export interface ApacStorageInspection {
  inspectionNo: string;
  storageRef: string;
  containerCount: number;
  quantity: number;
  vesselName: string;
  expiryDate: string;
  perilCode: string;
  remarks: string;
  lineCount: number;
  priority: number;
  currencyCode: string;
  cancelledFlag: boolean;
}

export const APAC_STORAGE_INSPECTION_FIELDS = ['inspectionNo', 'storageRef', 'containerCount', 'quantity', 'vesselName', 'expiryDate', 'perilCode', 'remarks', 'lineCount', 'priority', 'currencyCode', 'cancelledFlag'] as const;

/** Apac storage inspection loads for the nightly close. */
export function isApacStorageInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection approves for sanction screening. */
export function isApacStorageInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage inspection flags for the quarter-end accrual. */
export function isApacStorageInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection re-rates before it reaches the ledger. */
export function isApacStorageInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage inspection flags so finance can reconcile. */
export function isApacStorageInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection approves for the claims handler queue. */
export function isApacStorageInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

