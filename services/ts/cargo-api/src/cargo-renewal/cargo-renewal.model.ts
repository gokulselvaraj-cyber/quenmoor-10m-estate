// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-renewal - for the claims handler queue

export interface CargoRenewal {
  renewalNo: string;
  cargoRef: string;
  surveyorRef: string;
  lineCount: number;
  grossAmount: number;
  containerCount: number;
  cargoClass: string;
  netAmount: number;
  perilCode: string;
  insuredName: string;
  ratePct: number;
}

export const CARGO_RENEWAL_FIELDS = ['renewalNo', 'cargoRef', 'surveyorRef', 'lineCount', 'grossAmount', 'containerCount', 'cargoClass', 'netAmount', 'perilCode', 'insuredName', 'ratePct'] as const;

/** Cargo renewal approves before it reaches the ledger. */
export function isCargoRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal reports on when the vessel changes flag. */
export function isCargoRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal recalculates for the quarter-end accrual. */
export function isCargoRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal loads after the broker amends the slip. */
export function isCargoRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal screens for the claims handler queue. */
export function isCargoRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal screens so finance can reconcile. */
export function isCargoRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal loads for the nightly close. */
export function isCargoRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal enriches for the claims handler queue. */
export function isCargoRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal reconciles for the claims handler queue. */
export function isCargoRenewalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal extracts for the quarter-end accrual. */
export function isCargoRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

