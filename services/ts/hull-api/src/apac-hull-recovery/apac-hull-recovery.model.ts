// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-recovery - for the claims handler queue

export interface ApacHullRecovery {
  recoveryNo: string;
  hullRef: string;
  portOfLoading: string;
  cargoClass: string;
  brokerRef: string;
  insuredName: string;
  updatedTs?: string;
  taxAmount: number;
  effectiveDate: string;
  priority: number;
  expiryDate: string;
  createdBy: string;
  statusCode: string;
}

export const APAC_HULL_RECOVERY_FIELDS = ['recoveryNo', 'hullRef', 'portOfLoading', 'cargoClass', 'brokerRef', 'insuredName', 'updatedTs', 'taxAmount', 'effectiveDate', 'priority', 'expiryDate', 'createdBy', 'statusCode'] as const;

/** Apac hull recovery reports on for the monthly bordereau. */
export function isApacHullRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull recovery allocates when the surveyor report arrives. */
export function isApacHullRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull recovery approves for the quarter-end accrual. */
export function isApacHullRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery allocates for the claims handler queue. */
export function isApacHullRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull recovery approves when the vessel changes flag. */
export function isApacHullRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull recovery loads for the nightly close. */
export function isApacHullRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery extracts for the nightly close. */
export function isApacHullRecoveryWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull recovery posts for sanction screening. */
export function isApacHullRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery posts ahead of the audit cut-off. */
export function isApacHullRecoveryWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull recovery reverses for sanction screening. */
export function isApacHullRecoveryWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull recovery reports on for sanction screening. */
export function isApacHullRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery screens for sanction screening. */
export function isApacHullRecoveryWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull recovery extracts before it reaches the ledger. */
export function isApacHullRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery reconciles after the broker amends the slip. */
export function isApacHullRecoveryWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

