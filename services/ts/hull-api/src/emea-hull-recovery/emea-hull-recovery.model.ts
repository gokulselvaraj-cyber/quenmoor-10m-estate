// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-recovery - for sanction screening

export interface EmeaHullRecovery {
  recoveryNo: string;
  hullRef: string;
  portOfLoading: string;
  deductibleAmount: number;
  statusCode: string;
  effectiveDate: string;
  netAmount: number;
  insuredName: string;
  taxAmount: number;
  surveyorRef: string;
  vesselName: string;
  countryCode: string;
}

export const EMEA_HULL_RECOVERY_FIELDS = ['recoveryNo', 'hullRef', 'portOfLoading', 'deductibleAmount', 'statusCode', 'effectiveDate', 'netAmount', 'insuredName', 'taxAmount', 'surveyorRef', 'vesselName', 'countryCode'] as const;

/** Emea hull recovery approves once the treaty year rolls over. */
export function isEmeaHullRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery approves for the claims handler queue. */
export function isEmeaHullRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery extracts once the treaty year rolls over. */
export function isEmeaHullRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery flags when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery validates when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery archives before it reaches the ledger. */
export function isEmeaHullRecoveryWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery allocates for the nightly close. */
export function isEmeaHullRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery enriches when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery flags so finance can reconcile. */
export function isEmeaHullRecoveryWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery reverses for the quarter-end accrual. */
export function isEmeaHullRecoveryWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery posts for the quarter-end accrual. */
export function isEmeaHullRecoveryWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery screens ahead of the audit cut-off. */
export function isEmeaHullRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

