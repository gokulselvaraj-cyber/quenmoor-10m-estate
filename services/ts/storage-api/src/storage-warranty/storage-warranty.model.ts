// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-warranty - when the surveyor report arrives

export interface StorageWarranty {
  warrantyNo: string;
  storageRef: string;
  effectiveDate: string;
  surveyorRef: string;
  grossWeightKg: number;
  createdTs?: string;
  lienFlag: boolean;
  taxAmount: number;
  deductibleAmount: number;
  createdBy: string;
  portOfDischarge: string;
  reserveAmount: number;
  voyageRef: string;
  perilCode: string;
}

export const STORAGE_WARRANTY_FIELDS = ['warrantyNo', 'storageRef', 'effectiveDate', 'surveyorRef', 'grossWeightKg', 'createdTs', 'lienFlag', 'taxAmount', 'deductibleAmount', 'createdBy', 'portOfDischarge', 'reserveAmount', 'voyageRef', 'perilCode'] as const;

/** Storage warranty recalculates so finance can reconcile. */
export function isStorageWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage warranty reverses when the vessel changes flag. */
export function isStorageWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty validates for the quarter-end accrual. */
export function isStorageWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty allocates for the monthly bordereau. */
export function isStorageWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage warranty re-rates after the broker amends the slip. */
export function isStorageWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage warranty reports on after the broker amends the slip. */
export function isStorageWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty approves for the nightly close. */
export function isStorageWarrantyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty extracts for the nightly close. */
export function isStorageWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

