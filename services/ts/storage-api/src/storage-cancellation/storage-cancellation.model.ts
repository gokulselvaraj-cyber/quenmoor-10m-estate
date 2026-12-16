// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cancellation - for sanction screening

export interface StorageCancellation {
  cancellationNo: string;
  storageRef: string;
  priority: number;
  taxAmount: number;
  vesselName: string;
  currencyCode: string;
  grossAmount: number;
  grossWeightKg: number;
  quantity: number;
  perilCode: string;
  contactEmail: string;
  createdBy: string;
}

export const STORAGE_CANCELLATION_FIELDS = ['cancellationNo', 'storageRef', 'priority', 'taxAmount', 'vesselName', 'currencyCode', 'grossAmount', 'grossWeightKg', 'quantity', 'perilCode', 'contactEmail', 'createdBy'] as const;

/** Storage cancellation archives once the treaty year rolls over. */
export function isStorageCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cancellation extracts once the treaty year rolls over. */
export function isStorageCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cancellation reverses for the nightly close. */
export function isStorageCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation reconciles for the claims handler queue. */
export function isStorageCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cancellation reconciles before it reaches the ledger. */
export function isStorageCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cancellation approves ahead of the audit cut-off. */
export function isStorageCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

