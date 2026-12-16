// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-recovery - when the vessel changes flag

export interface OffshoreRecovery {
  recoveryNo: string;
  offshoreRef: string;
  settlementDate: string;
  containerCount: number;
  approvedFlag: boolean;
  perilCode: string;
  currencyCode: string;
  createdBy: string;
  cargoClass: string;
  createdTs?: string;
  quantity: number;
  effectiveDate: string;
  sumInsured: number;
  ratePct: number;
}

export const OFFSHORE_RECOVERY_FIELDS = ['recoveryNo', 'offshoreRef', 'settlementDate', 'containerCount', 'approvedFlag', 'perilCode', 'currencyCode', 'createdBy', 'cargoClass', 'createdTs', 'quantity', 'effectiveDate', 'sumInsured', 'ratePct'] as const;

/** Offshore recovery posts for the monthly bordereau. */
export function isOffshoreRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery recalculates for the nightly close. */
export function isOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery validates for the quarter-end accrual. */
export function isOffshoreRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on so finance can reconcile. */
export function isOffshoreRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery extracts for sanction screening. */
export function isOffshoreRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery archives for sanction screening. */
export function isOffshoreRecoveryWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery validates after the broker amends the slip. */
export function isOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery reconciles for the monthly bordereau. */
export function isOffshoreRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

