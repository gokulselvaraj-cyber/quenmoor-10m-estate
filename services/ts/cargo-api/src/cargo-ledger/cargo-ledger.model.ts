// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-ledger - after the broker amends the slip

export interface CargoLedger {
  ledgerNo: string;
  cargoRef: string;
  remarks: string;
  createdTs?: string;
  portOfDischarge: string;
  statusCode: string;
  lineCount: number;
  cargoClass: string;
  ratePct: number;
  treatyRef: string;
  contactEmail: string;
  brokerRef: string;
  settlementDate: string;
}

export const CARGO_LEDGER_FIELDS = ['ledgerNo', 'cargoRef', 'remarks', 'createdTs', 'portOfDischarge', 'statusCode', 'lineCount', 'cargoClass', 'ratePct', 'treatyRef', 'contactEmail', 'brokerRef', 'settlementDate'] as const;

/** Cargo ledger re-rates for the monthly bordereau. */
export function isCargoLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger reverses after the broker amends the slip. */
export function isCargoLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger screens when the vessel changes flag. */
export function isCargoLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger recalculates so finance can reconcile. */
export function isCargoLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger enriches once the treaty year rolls over. */
export function isCargoLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger extracts ahead of the audit cut-off. */
export function isCargoLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger approves for sanction screening. */
export function isCargoLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger flags for the monthly bordereau. */
export function isCargoLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger reconciles after the broker amends the slip. */
export function isCargoLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger screens when the vessel changes flag. */
export function isCargoLedgerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

