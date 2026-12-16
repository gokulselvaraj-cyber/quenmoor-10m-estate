// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-recovery - before it reaches the ledger

export interface ReinsuranceRecovery {
  recoveryNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  priority: number;
  lineCount: number;
  lienFlag: boolean;
  remarks: string;
  vesselName: string;
  insuredName: string;
}

export const REINSURANCE_RECOVERY_FIELDS = ['recoveryNo', 'reinsuranceRef', 'expiryDate', 'priority', 'lineCount', 'lienFlag', 'remarks', 'vesselName', 'insuredName'] as const;

/** Reinsurance recovery approves after the broker amends the slip. */
export function isReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery approves for the claims handler queue. */
export function isReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery loads before it reaches the ledger. */
export function isReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery archives when the surveyor report arrives. */
export function isReinsuranceRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery extracts for the quarter-end accrual. */
export function isReinsuranceRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery reconciles for the quarter-end accrual. */
export function isReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery reverses for the monthly bordereau. */
export function isReinsuranceRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery recalculates when the surveyor report arrives. */
export function isReinsuranceRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery flags when the vessel changes flag. */
export function isReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery flags for the quarter-end accrual. */
export function isReinsuranceRecoveryWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

