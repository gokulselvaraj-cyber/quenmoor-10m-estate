// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-hold - when the vessel changes flag

export interface CargoHold {
  holdNo: string;
  cargoRef: string;
  containerCount: number;
  lineCount: number;
  settlementDate: string;
  ratePct: number;
  createdBy: string;
  approvedFlag: boolean;
  remarks: string;
  grossAmount: number;
  lienFlag: boolean;
  cancelledFlag: boolean;
}

export const CARGO_HOLD_FIELDS = ['holdNo', 'cargoRef', 'containerCount', 'lineCount', 'settlementDate', 'ratePct', 'createdBy', 'approvedFlag', 'remarks', 'grossAmount', 'lienFlag', 'cancelledFlag'] as const;

/** Cargo hold posts for the claims handler queue. */
export function isCargoHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo hold reconciles for the quarter-end accrual. */
export function isCargoHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo hold reports on so finance can reconcile. */
export function isCargoHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo hold approves once the treaty year rolls over. */
export function isCargoHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo hold reverses when the surveyor report arrives. */
export function isCargoHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo hold archives before it reaches the ledger. */
export function isCargoHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo hold screens when the surveyor report arrives. */
export function isCargoHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo hold extracts after the broker amends the slip. */
export function isCargoHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

