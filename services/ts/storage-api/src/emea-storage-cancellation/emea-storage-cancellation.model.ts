// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cancellation - so finance can reconcile

export interface EmeaStorageCancellation {
  cancellationNo: string;
  storageRef: string;
  updatedTs?: string;
  createdBy: string;
  contactEmail: string;
  netAmount: number;
  createdTs?: string;
  settlementDate: string;
  lineCount: number;
  statusCode: string;
}

export const EMEA_STORAGE_CANCELLATION_FIELDS = ['cancellationNo', 'storageRef', 'updatedTs', 'createdBy', 'contactEmail', 'netAmount', 'createdTs', 'settlementDate', 'lineCount', 'statusCode'] as const;

/** Emea storage cancellation screens for the nightly close. */
export function isEmeaStorageCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation re-rates for the monthly bordereau. */
export function isEmeaStorageCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches for the quarter-end accrual. */
export function isEmeaStorageCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation approves when the vessel changes flag. */
export function isEmeaStorageCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation approves ahead of the audit cut-off. */
export function isEmeaStorageCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches before it reaches the ledger. */
export function isEmeaStorageCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation archives so finance can reconcile. */
export function isEmeaStorageCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches before it reaches the ledger. */
export function isEmeaStorageCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation recalculates after the broker amends the slip. */
export function isEmeaStorageCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation reconciles before it reaches the ledger. */
export function isEmeaStorageCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

