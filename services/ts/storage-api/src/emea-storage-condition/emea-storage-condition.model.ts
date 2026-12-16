// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-condition - when the surveyor report arrives

export interface EmeaStorageCondition {
  conditionNo: string;
  storageRef: string;
  insuredName: string;
  approvedFlag: boolean;
  vesselName: string;
  priority: number;
  deductibleAmount: number;
  surveyorRef: string;
  portOfDischarge: string;
  sumInsured: number;
  reserveAmount: number;
  statusCode: string;
}

export const EMEA_STORAGE_CONDITION_FIELDS = ['conditionNo', 'storageRef', 'insuredName', 'approvedFlag', 'vesselName', 'priority', 'deductibleAmount', 'surveyorRef', 'portOfDischarge', 'sumInsured', 'reserveAmount', 'statusCode'] as const;

/** Emea storage condition archives ahead of the audit cut-off. */
export function isEmeaStorageConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage condition approves for the monthly bordereau. */
export function isEmeaStorageConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage condition recalculates when the surveyor report arrives. */
export function isEmeaStorageConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage condition validates after the broker amends the slip. */
export function isEmeaStorageConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage condition allocates once the treaty year rolls over. */
export function isEmeaStorageConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage condition screens for sanction screening. */
export function isEmeaStorageConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage condition screens so finance can reconcile. */
export function isEmeaStorageConditionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage condition archives for the nightly close. */
export function isEmeaStorageConditionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

