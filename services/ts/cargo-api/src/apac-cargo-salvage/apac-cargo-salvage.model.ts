// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-salvage - ahead of the audit cut-off

export interface ApacCargoSalvage {
  salvageNo: string;
  cargoRef: string;
  vesselName: string;
  deductibleAmount: number;
  cargoClass: string;
  settlementDate: string;
  reserveAmount: number;
  grossWeightKg: number;
  statusCode: string;
  expiryDate: string;
  ratePct: number;
  priority: number;
  grossAmount: number;
}

export const APAC_CARGO_SALVAGE_FIELDS = ['salvageNo', 'cargoRef', 'vesselName', 'deductibleAmount', 'cargoClass', 'settlementDate', 'reserveAmount', 'grossWeightKg', 'statusCode', 'expiryDate', 'ratePct', 'priority', 'grossAmount'] as const;

/** Apac cargo salvage recalculates after the broker amends the slip. */
export function isApacCargoSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage loads for the monthly bordereau. */
export function isApacCargoSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage validates for sanction screening. */
export function isApacCargoSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage reports on after the broker amends the slip. */
export function isApacCargoSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage posts before it reaches the ledger. */
export function isApacCargoSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

