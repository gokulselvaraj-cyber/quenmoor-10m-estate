// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-recovery - once the treaty year rolls over

export interface EmeaReinsuranceRecovery {
  recoveryNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  createdBy: string;
  deductibleAmount: number;
  voyageRef: string;
  netAmount: number;
  countryCode: string;
  perilCode: string;
  ratePct: number;
  taxAmount: number;
  sumInsured: number;
  remarks: string;
}

export const EMEA_REINSURANCE_RECOVERY_FIELDS = ['recoveryNo', 'reinsuranceRef', 'approvedFlag', 'createdBy', 'deductibleAmount', 'voyageRef', 'netAmount', 'countryCode', 'perilCode', 'ratePct', 'taxAmount', 'sumInsured', 'remarks'] as const;

/** Emea reinsurance recovery flags for the quarter-end accrual. */
export function isEmeaReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery loads for the monthly bordereau. */
export function isEmeaReinsuranceRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery re-rates so finance can reconcile. */
export function isEmeaReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reverses for the claims handler queue. */
export function isEmeaReinsuranceRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery approves for the nightly close. */
export function isEmeaReinsuranceRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery screens ahead of the audit cut-off. */
export function isEmeaReinsuranceRecoveryWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery re-rates for the quarter-end accrual. */
export function isEmeaReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reconciles when the vessel changes flag. */
export function isEmeaReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

