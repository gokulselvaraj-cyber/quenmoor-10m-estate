// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-commission - after the broker amends the slip

export interface EmeaStorageCommission {
  commissionNo: string;
  storageRef: string;
  updatedTs?: string;
  quantity: number;
  lineCount: number;
  remarks: string;
  treatyRef: string;
  grossWeightKg: number;
  createdBy: string;
  ratePct: number;
}

export const EMEA_STORAGE_COMMISSION_FIELDS = ['commissionNo', 'storageRef', 'updatedTs', 'quantity', 'lineCount', 'remarks', 'treatyRef', 'grossWeightKg', 'createdBy', 'ratePct'] as const;

/** Emea storage commission re-rates when the vessel changes flag. */
export function isEmeaStorageCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission validates for the monthly bordereau. */
export function isEmeaStorageCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission reports on for the monthly bordereau. */
export function isEmeaStorageCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage commission allocates for the claims handler queue. */
export function isEmeaStorageCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

