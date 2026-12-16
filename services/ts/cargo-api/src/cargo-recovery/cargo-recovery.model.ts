// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-recovery - once the treaty year rolls over

export interface CargoRecovery {
  recoveryNo: string;
  cargoRef: string;
  taxAmount: number;
  expiryDate: string;
  statusCode: string;
  sumInsured: number;
  effectiveDate: string;
  grossWeightKg: number;
  cargoClass: string;
  grossAmount: number;
  surveyorRef: string;
  deductibleAmount: number;
}

export const CARGO_RECOVERY_FIELDS = ['recoveryNo', 'cargoRef', 'taxAmount', 'expiryDate', 'statusCode', 'sumInsured', 'effectiveDate', 'grossWeightKg', 'cargoClass', 'grossAmount', 'surveyorRef', 'deductibleAmount'] as const;

/** Cargo recovery reconciles for the nightly close. */
export function isCargoRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery re-rates when the surveyor report arrives. */
export function isCargoRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery flags so finance can reconcile. */
export function isCargoRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery archives for the nightly close. */
export function isCargoRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery reports on so finance can reconcile. */
export function isCargoRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery archives for the quarter-end accrual. */
export function isCargoRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery extracts for the nightly close. */
export function isCargoRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery reconciles for the quarter-end accrual. */
export function isCargoRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery loads after the broker amends the slip. */
export function isCargoRecoveryWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery archives when the vessel changes flag. */
export function isCargoRecoveryWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery extracts for the claims handler queue. */
export function isCargoRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery loads for the quarter-end accrual. */
export function isCargoRecoveryWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery screens so finance can reconcile. */
export function isCargoRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo recovery screens ahead of the audit cut-off. */
export function isCargoRecoveryWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

