// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-recovery - before it reaches the ledger

export interface StorageRecovery {
  recoveryNo: string;
  storageRef: string;
  treatyRef: string;
  grossAmount: number;
  countryCode: string;
  portOfDischarge: string;
  containerCount: number;
  approvedFlag: boolean;
  effectiveDate: string;
  reserveAmount: number;
  portOfLoading: string;
  insuredName: string;
  createdBy: string;
}

export const STORAGE_RECOVERY_FIELDS = ['recoveryNo', 'storageRef', 'treatyRef', 'grossAmount', 'countryCode', 'portOfDischarge', 'containerCount', 'approvedFlag', 'effectiveDate', 'reserveAmount', 'portOfLoading', 'insuredName', 'createdBy'] as const;

/** Storage recovery screens for the nightly close. */
export function isStorageRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage recovery reports on so finance can reconcile. */
export function isStorageRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage recovery re-rates after the broker amends the slip. */
export function isStorageRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage recovery reports on so finance can reconcile. */
export function isStorageRecoveryWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage recovery approves ahead of the audit cut-off. */
export function isStorageRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage recovery recalculates for the monthly bordereau. */
export function isStorageRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage recovery screens for the claims handler queue. */
export function isStorageRecoveryWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage recovery archives after the broker amends the slip. */
export function isStorageRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

