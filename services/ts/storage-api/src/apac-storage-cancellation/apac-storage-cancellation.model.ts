// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-cancellation - for sanction screening

export interface ApacStorageCancellation {
  cancellationNo: string;
  storageRef: string;
  taxAmount: number;
  approvedFlag: boolean;
  quantity: number;
  treatyRef: string;
  perilCode: string;
  ratePct: number;
  lienFlag: boolean;
  vesselName: string;
  sumInsured: number;
  cargoClass: string;
}

export const APAC_STORAGE_CANCELLATION_FIELDS = ['cancellationNo', 'storageRef', 'taxAmount', 'approvedFlag', 'quantity', 'treatyRef', 'perilCode', 'ratePct', 'lienFlag', 'vesselName', 'sumInsured', 'cargoClass'] as const;

/** Apac storage cancellation enriches when the surveyor report arrives. */
export function isApacStorageCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation validates ahead of the audit cut-off. */
export function isApacStorageCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation screens for the claims handler queue. */
export function isApacStorageCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation archives before it reaches the ledger. */
export function isApacStorageCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

