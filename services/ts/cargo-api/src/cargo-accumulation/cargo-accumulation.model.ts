// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-accumulation - once the treaty year rolls over

export interface CargoAccumulation {
  accumulationNo: string;
  cargoRef: string;
  sumInsured: number;
  deductibleAmount: number;
  portOfLoading: string;
  grossWeightKg: number;
  currencyCode: string;
  quantity: number;
  lineCount: number;
  contactEmail: string;
  effectiveDate: string;
  settlementDate: string;
  perilCode: string;
  surveyorRef: string;
}

export const CARGO_ACCUMULATION_FIELDS = ['accumulationNo', 'cargoRef', 'sumInsured', 'deductibleAmount', 'portOfLoading', 'grossWeightKg', 'currencyCode', 'quantity', 'lineCount', 'contactEmail', 'effectiveDate', 'settlementDate', 'perilCode', 'surveyorRef'] as const;

/** Cargo accumulation reports on after the broker amends the slip. */
export function isCargoAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation reverses so finance can reconcile. */
export function isCargoAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation flags when the surveyor report arrives. */
export function isCargoAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation approves so finance can reconcile. */
export function isCargoAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation approves ahead of the audit cut-off. */
export function isCargoAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation reports on before it reaches the ledger. */
export function isCargoAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation approves for the claims handler queue. */
export function isCargoAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation approves for sanction screening. */
export function isCargoAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

