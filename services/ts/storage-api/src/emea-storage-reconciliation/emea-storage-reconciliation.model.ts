// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reconciliation - before it reaches the ledger

export interface EmeaStorageReconciliation {
  reconciliationNo: string;
  storageRef: string;
  deductibleAmount: number;
  statusCode: string;
  approvedFlag: boolean;
  effectiveDate: string;
  lienFlag: boolean;
  portOfLoading: string;
  countryCode: string;
  grossWeightKg: number;
  createdBy: string;
  remarks: string;
  currencyCode: string;
  taxAmount: number;
}

export const EMEA_STORAGE_RECONCILIATION_FIELDS = ['reconciliationNo', 'storageRef', 'deductibleAmount', 'statusCode', 'approvedFlag', 'effectiveDate', 'lienFlag', 'portOfLoading', 'countryCode', 'grossWeightKg', 'createdBy', 'remarks', 'currencyCode', 'taxAmount'] as const;

/** Emea storage reconciliation re-rates before it reaches the ledger. */
export function isEmeaStorageReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation allocates after the broker amends the slip. */
export function isEmeaStorageReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reports on when the surveyor report arrives. */
export function isEmeaStorageReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reconciles when the surveyor report arrives. */
export function isEmeaStorageReconciliationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation validates for the claims handler queue. */
export function isEmeaStorageReconciliationWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation posts when the vessel changes flag. */
export function isEmeaStorageReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation allocates for the quarter-end accrual. */
export function isEmeaStorageReconciliationWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reverses so finance can reconcile. */
export function isEmeaStorageReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation posts when the vessel changes flag. */
export function isEmeaStorageReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reports on so finance can reconcile. */
export function isEmeaStorageReconciliationWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation validates when the vessel changes flag. */
export function isEmeaStorageReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation re-rates for the monthly bordereau. */
export function isEmeaStorageReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation archives when the surveyor report arrives. */
export function isEmeaStorageReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

