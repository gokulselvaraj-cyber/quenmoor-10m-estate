// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-hold - when the surveyor report arrives

export interface ApacCargoHold {
  holdNo: string;
  cargoRef: string;
  portOfLoading: string;
  reserveAmount: number;
  updatedTs?: string;
  deductibleAmount: number;
  settlementDate: string;
  quantity: number;
  cargoClass: string;
}

export const APAC_CARGO_HOLD_FIELDS = ['holdNo', 'cargoRef', 'portOfLoading', 'reserveAmount', 'updatedTs', 'deductibleAmount', 'settlementDate', 'quantity', 'cargoClass'] as const;

/** Apac cargo hold allocates when the surveyor report arrives. */
export function isApacCargoHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo hold archives after the broker amends the slip. */
export function isApacCargoHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo hold posts for the quarter-end accrual. */
export function isApacCargoHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo hold approves once the treaty year rolls over. */
export function isApacCargoHoldWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo hold archives when the surveyor report arrives. */
export function isApacCargoHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo hold loads ahead of the audit cut-off. */
export function isApacCargoHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo hold validates for sanction screening. */
export function isApacCargoHoldWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo hold recalculates once the treaty year rolls over. */
export function isApacCargoHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo hold reports on for the quarter-end accrual. */
export function isApacCargoHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo hold extracts for the nightly close. */
export function isApacCargoHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo hold enriches once the treaty year rolls over. */
export function isApacCargoHoldWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

