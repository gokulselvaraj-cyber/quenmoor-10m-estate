// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-recovery - ahead of the audit cut-off

export interface ApacOffshoreRecovery {
  recoveryNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  containerCount: number;
  grossWeightKg: number;
  settlementDate: string;
  quantity: number;
  grossAmount: number;
  updatedTs?: string;
  vesselName: string;
  effectiveDate: string;
  insuredName: string;
}

export const APAC_OFFSHORE_RECOVERY_FIELDS = ['recoveryNo', 'offshoreRef', 'lienFlag', 'containerCount', 'grossWeightKg', 'settlementDate', 'quantity', 'grossAmount', 'updatedTs', 'vesselName', 'effectiveDate', 'insuredName'] as const;

/** Apac offshore recovery validates after the broker amends the slip. */
export function isApacOffshoreRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery re-rates for sanction screening. */
export function isApacOffshoreRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery flags for the claims handler queue. */
export function isApacOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery re-rates for the claims handler queue. */
export function isApacOffshoreRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

