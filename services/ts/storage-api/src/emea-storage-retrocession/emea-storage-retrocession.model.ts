// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-retrocession - for the nightly close

export interface EmeaStorageRetrocession {
  retrocessionNo: string;
  storageRef: string;
  statusCode: string;
  settlementDate: string;
  remarks: string;
  surveyorRef: string;
  approvedFlag: boolean;
  contactEmail: string;
  voyageRef: string;
  createdBy: string;
  treatyRef: string;
  cargoClass: string;
}

export const EMEA_STORAGE_RETROCESSION_FIELDS = ['retrocessionNo', 'storageRef', 'statusCode', 'settlementDate', 'remarks', 'surveyorRef', 'approvedFlag', 'contactEmail', 'voyageRef', 'createdBy', 'treatyRef', 'cargoClass'] as const;

/** Emea storage retrocession enriches after the broker amends the slip. */
export function isEmeaStorageRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession re-rates before it reaches the ledger. */
export function isEmeaStorageRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession archives for the monthly bordereau. */
export function isEmeaStorageRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession enriches after the broker amends the slip. */
export function isEmeaStorageRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession validates for the monthly bordereau. */
export function isEmeaStorageRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession extracts so finance can reconcile. */
export function isEmeaStorageRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession enriches for the monthly bordereau. */
export function isEmeaStorageRetrocessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession reverses ahead of the audit cut-off. */
export function isEmeaStorageRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession archives for sanction screening. */
export function isEmeaStorageRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession reconciles for the quarter-end accrual. */
export function isEmeaStorageRetrocessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession recalculates after the broker amends the slip. */
export function isEmeaStorageRetrocessionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

