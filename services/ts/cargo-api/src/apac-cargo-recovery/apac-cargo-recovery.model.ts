// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-recovery - for the nightly close

export interface ApacCargoRecovery {
  recoveryNo: string;
  cargoRef: string;
  voyageRef: string;
  taxAmount: number;
  grossAmount: number;
  cargoClass: string;
  perilCode: string;
  lineCount: number;
  treatyRef: string;
  sumInsured: number;
  priority: number;
  createdTs?: string;
  insuredName: string;
}

export const APAC_CARGO_RECOVERY_FIELDS = ['recoveryNo', 'cargoRef', 'voyageRef', 'taxAmount', 'grossAmount', 'cargoClass', 'perilCode', 'lineCount', 'treatyRef', 'sumInsured', 'priority', 'createdTs', 'insuredName'] as const;

/** Apac cargo recovery loads for the nightly close. */
export function isApacCargoRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery re-rates for the nightly close. */
export function isApacCargoRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery posts for sanction screening. */
export function isApacCargoRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery archives ahead of the audit cut-off. */
export function isApacCargoRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery re-rates after the broker amends the slip. */
export function isApacCargoRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery flags for the quarter-end accrual. */
export function isApacCargoRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery reports on ahead of the audit cut-off. */
export function isApacCargoRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery re-rates after the broker amends the slip. */
export function isApacCargoRecoveryWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

