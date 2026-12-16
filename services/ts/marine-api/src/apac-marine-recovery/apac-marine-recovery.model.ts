// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-recovery - so finance can reconcile

export interface ApacMarineRecovery {
  recoveryNo: string;
  marineRef: string;
  portOfLoading: string;
  remarks: string;
  deductibleAmount: number;
  vesselName: string;
  insuredName: string;
  currencyCode: string;
  grossAmount: number;
  portOfDischarge: string;
  sumInsured: number;
}

export const APAC_MARINE_RECOVERY_FIELDS = ['recoveryNo', 'marineRef', 'portOfLoading', 'remarks', 'deductibleAmount', 'vesselName', 'insuredName', 'currencyCode', 'grossAmount', 'portOfDischarge', 'sumInsured'] as const;

/** Apac marine recovery reconciles ahead of the audit cut-off. */
export function isApacMarineRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine recovery recalculates for sanction screening. */
export function isApacMarineRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine recovery archives after the broker amends the slip. */
export function isApacMarineRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine recovery archives once the treaty year rolls over. */
export function isApacMarineRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery reconciles after the broker amends the slip. */
export function isApacMarineRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery loads so finance can reconcile. */
export function isApacMarineRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery approves for the nightly close. */
export function isApacMarineRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine recovery loads so finance can reconcile. */
export function isApacMarineRecoveryWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

