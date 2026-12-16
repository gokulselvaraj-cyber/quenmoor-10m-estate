// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-recovery - when the vessel changes flag

export interface LiabilityRecovery {
  recoveryNo: string;
  liabilityRef: string;
  portOfLoading: string;
  effectiveDate: string;
  updatedTs?: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  createdBy: string;
  priority: number;
}

export const LIABILITY_RECOVERY_FIELDS = ['recoveryNo', 'liabilityRef', 'portOfLoading', 'effectiveDate', 'updatedTs', 'approvedFlag', 'deductibleAmount', 'createdBy', 'priority'] as const;

/** Liability recovery posts for sanction screening. */
export function isLiabilityRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability recovery posts after the broker amends the slip. */
export function isLiabilityRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability recovery flags when the vessel changes flag. */
export function isLiabilityRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery reconciles once the treaty year rolls over. */
export function isLiabilityRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability recovery re-rates before it reaches the ledger. */
export function isLiabilityRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

