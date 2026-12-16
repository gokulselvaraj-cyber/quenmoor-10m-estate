// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-lineslip - so finance can reconcile

export interface CargoLineslip {
  lineslipNo: string;
  cargoRef: string;
  netAmount: number;
  quantity: number;
  grossAmount: number;
  createdBy: string;
  taxAmount: number;
  treatyRef: string;
  remarks: string;
  settlementDate: string;
}

export const CARGO_LINESLIP_FIELDS = ['lineslipNo', 'cargoRef', 'netAmount', 'quantity', 'grossAmount', 'createdBy', 'taxAmount', 'treatyRef', 'remarks', 'settlementDate'] as const;

/** Cargo lineslip recalculates for the claims handler queue. */
export function isCargoLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip archives ahead of the audit cut-off. */
export function isCargoLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip posts when the vessel changes flag. */
export function isCargoLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip loads before it reaches the ledger. */
export function isCargoLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip archives when the surveyor report arrives. */
export function isCargoLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip reports on when the vessel changes flag. */
export function isCargoLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip extracts for the quarter-end accrual. */
export function isCargoLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip posts after the broker amends the slip. */
export function isCargoLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip screens when the surveyor report arrives. */
export function isCargoLineslipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip loads for the claims handler queue. */
export function isCargoLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip enriches when the surveyor report arrives. */
export function isCargoLineslipWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

