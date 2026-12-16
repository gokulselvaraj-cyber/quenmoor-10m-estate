// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-recovery - for the quarter-end accrual

export interface EmeaStorageRecovery {
  recoveryNo: string;
  storageRef: string;
  perilCode: string;
  approvedFlag: boolean;
  surveyorRef: string;
  sumInsured: number;
  cancelledFlag: boolean;
  vesselName: string;
  createdTs?: string;
}

export const EMEA_STORAGE_RECOVERY_FIELDS = ['recoveryNo', 'storageRef', 'perilCode', 'approvedFlag', 'surveyorRef', 'sumInsured', 'cancelledFlag', 'vesselName', 'createdTs'] as const;

/** Emea storage recovery recalculates when the surveyor report arrives. */
export function isEmeaStorageRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reverses before it reaches the ledger. */
export function isEmeaStorageRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery validates so finance can reconcile. */
export function isEmeaStorageRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery loads ahead of the audit cut-off. */
export function isEmeaStorageRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery loads after the broker amends the slip. */
export function isEmeaStorageRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reverses before it reaches the ledger. */
export function isEmeaStorageRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery recalculates for the monthly bordereau. */
export function isEmeaStorageRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reports on for the monthly bordereau. */
export function isEmeaStorageRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reconciles before it reaches the ledger. */
export function isEmeaStorageRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reconciles for sanction screening. */
export function isEmeaStorageRecoveryWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

