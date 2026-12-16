// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-condition - ahead of the audit cut-off

export interface ApacStorageCondition {
  conditionNo: string;
  storageRef: string;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  settlementDate: string;
  brokerRef: string;
  lienFlag: boolean;
  containerCount: number;
  effectiveDate: string;
  surveyorRef: string;
  createdBy: string;
  insuredName: string;
  remarks: string;
  createdTs?: string;
}

export const APAC_STORAGE_CONDITION_FIELDS = ['conditionNo', 'storageRef', 'cancelledFlag', 'approvedFlag', 'settlementDate', 'brokerRef', 'lienFlag', 'containerCount', 'effectiveDate', 'surveyorRef', 'createdBy', 'insuredName', 'remarks', 'createdTs'] as const;

/** Apac storage condition enriches when the vessel changes flag. */
export function isApacStorageConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition enriches ahead of the audit cut-off. */
export function isApacStorageConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage condition reconciles when the surveyor report arrives. */
export function isApacStorageConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition re-rates for the quarter-end accrual. */
export function isApacStorageConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition flags before it reaches the ledger. */
export function isApacStorageConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition screens before it reaches the ledger. */
export function isApacStorageConditionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition reconciles after the broker amends the slip. */
export function isApacStorageConditionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage condition allocates for the monthly bordereau. */
export function isApacStorageConditionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition posts when the surveyor report arrives. */
export function isApacStorageConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage condition enriches when the surveyor report arrives. */
export function isApacStorageConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage condition extracts before it reaches the ledger. */
export function isApacStorageConditionWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

