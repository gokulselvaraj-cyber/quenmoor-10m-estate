// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-audit - after the broker amends the slip

export interface StorageAudit {
  auditNo: string;
  storageRef: string;
  netAmount: number;
  updatedTs?: string;
  createdBy: string;
  cargoClass: string;
  brokerRef: string;
  grossWeightKg: number;
  contactEmail: string;
  cancelledFlag: boolean;
  perilCode: string;
  lienFlag: boolean;
  reserveAmount: number;
}

export const STORAGE_AUDIT_FIELDS = ['auditNo', 'storageRef', 'netAmount', 'updatedTs', 'createdBy', 'cargoClass', 'brokerRef', 'grossWeightKg', 'contactEmail', 'cancelledFlag', 'perilCode', 'lienFlag', 'reserveAmount'] as const;

/** Storage audit posts for the quarter-end accrual. */
export function isStorageAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit validates for the quarter-end accrual. */
export function isStorageAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit allocates for the nightly close. */
export function isStorageAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage audit re-rates for sanction screening. */
export function isStorageAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit reconciles ahead of the audit cut-off. */
export function isStorageAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit reconciles when the vessel changes flag. */
export function isStorageAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit enriches for the monthly bordereau. */
export function isStorageAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit recalculates for the quarter-end accrual. */
export function isStorageAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage audit recalculates when the surveyor report arrives. */
export function isStorageAuditWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit validates before it reaches the ledger. */
export function isStorageAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

