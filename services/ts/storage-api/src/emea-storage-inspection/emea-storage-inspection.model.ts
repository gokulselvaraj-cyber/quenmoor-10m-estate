// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-inspection - before it reaches the ledger

export interface EmeaStorageInspection {
  inspectionNo: string;
  storageRef: string;
  reserveAmount: number;
  countryCode: string;
  voyageRef: string;
  createdBy: string;
  expiryDate: string;
  insuredName: string;
  approvedFlag: boolean;
  grossWeightKg: number;
}

export const EMEA_STORAGE_INSPECTION_FIELDS = ['inspectionNo', 'storageRef', 'reserveAmount', 'countryCode', 'voyageRef', 'createdBy', 'expiryDate', 'insuredName', 'approvedFlag', 'grossWeightKg'] as const;

/** Emea storage inspection allocates for the monthly bordereau. */
export function isEmeaStorageInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection approves for the quarter-end accrual. */
export function isEmeaStorageInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection archives when the vessel changes flag. */
export function isEmeaStorageInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection loads for the monthly bordereau. */
export function isEmeaStorageInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection enriches for the nightly close. */
export function isEmeaStorageInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection loads after the broker amends the slip. */
export function isEmeaStorageInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection loads so finance can reconcile. */
export function isEmeaStorageInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage inspection reports on for the monthly bordereau. */
export function isEmeaStorageInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection flags so finance can reconcile. */
export function isEmeaStorageInspectionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage inspection screens once the treaty year rolls over. */
export function isEmeaStorageInspectionWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection extracts for the claims handler queue. */
export function isEmeaStorageInspectionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection screens for the monthly bordereau. */
export function isEmeaStorageInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection validates ahead of the audit cut-off. */
export function isEmeaStorageInspectionWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

