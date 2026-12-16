// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-slip - after the broker amends the slip

export interface ApacCargoSlip {
  slipNo: string;
  cargoRef: string;
  createdTs?: string;
  cargoClass: string;
  surveyorRef: string;
  ratePct: number;
  countryCode: string;
  portOfDischarge: string;
  deductibleAmount: number;
}

export const APAC_CARGO_SLIP_FIELDS = ['slipNo', 'cargoRef', 'createdTs', 'cargoClass', 'surveyorRef', 'ratePct', 'countryCode', 'portOfDischarge', 'deductibleAmount'] as const;

/** Apac cargo slip reverses for the nightly close. */
export function isApacCargoSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo slip posts before it reaches the ledger. */
export function isApacCargoSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip extracts for sanction screening. */
export function isApacCargoSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo slip extracts ahead of the audit cut-off. */
export function isApacCargoSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo slip loads so finance can reconcile. */
export function isApacCargoSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

