// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-instalment - for the quarter-end accrual

export interface EmeaCargoInstalment {
  instalmentNo: string;
  cargoRef: string;
  lienFlag: boolean;
  treatyRef: string;
  netAmount: number;
  grossWeightKg: number;
  voyageRef: string;
  approvedFlag: boolean;
  lineCount: number;
  containerCount: number;
  priority: number;
  ratePct: number;
}

export const EMEA_CARGO_INSTALMENT_FIELDS = ['instalmentNo', 'cargoRef', 'lienFlag', 'treatyRef', 'netAmount', 'grossWeightKg', 'voyageRef', 'approvedFlag', 'lineCount', 'containerCount', 'priority', 'ratePct'] as const;

/** Emea cargo instalment archives when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment screens once the treaty year rolls over. */
export function isEmeaCargoInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment recalculates for the quarter-end accrual. */
export function isEmeaCargoInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment loads for the claims handler queue. */
export function isEmeaCargoInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment extracts before it reaches the ledger. */
export function isEmeaCargoInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

