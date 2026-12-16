// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-recovery - ahead of the audit cut-off

export interface ApacStorageRecovery {
  recoveryNo: string;
  storageRef: string;
  approvedFlag: boolean;
  taxAmount: number;
  sumInsured: number;
  containerCount: number;
  statusCode: string;
  quantity: number;
  surveyorRef: string;
}

export const APAC_STORAGE_RECOVERY_FIELDS = ['recoveryNo', 'storageRef', 'approvedFlag', 'taxAmount', 'sumInsured', 'containerCount', 'statusCode', 'quantity', 'surveyorRef'] as const;

/** Apac storage recovery allocates for the claims handler queue. */
export function isApacStorageRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery screens for the claims handler queue. */
export function isApacStorageRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery allocates once the treaty year rolls over. */
export function isApacStorageRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reconciles for the quarter-end accrual. */
export function isApacStorageRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery posts when the vessel changes flag. */
export function isApacStorageRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery re-rates for the nightly close. */
export function isApacStorageRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

