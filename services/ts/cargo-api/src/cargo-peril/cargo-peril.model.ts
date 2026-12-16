// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-peril - when the surveyor report arrives

export interface CargoPeril {
  perilNo: string;
  cargoRef: string;
  insuredName: string;
  portOfLoading: string;
  statusCode: string;
  grossWeightKg: number;
  lineCount: number;
  voyageRef: string;
  createdTs?: string;
  ratePct: number;
}

export const CARGO_PERIL_FIELDS = ['perilNo', 'cargoRef', 'insuredName', 'portOfLoading', 'statusCode', 'grossWeightKg', 'lineCount', 'voyageRef', 'createdTs', 'ratePct'] as const;

/** Cargo peril validates when the vessel changes flag. */
export function isCargoPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril extracts for the quarter-end accrual. */
export function isCargoPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo peril reports on for the nightly close. */
export function isCargoPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo peril loads for the claims handler queue. */
export function isCargoPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo peril recalculates before it reaches the ledger. */
export function isCargoPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril validates for the nightly close. */
export function isCargoPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo peril validates for sanction screening. */
export function isCargoPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo peril recalculates for the nightly close. */
export function isCargoPerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo peril archives when the vessel changes flag. */
export function isCargoPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

