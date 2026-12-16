// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-ledger - after the broker amends the slip

export interface MarineLedger {
  ledgerNo: string;
  marineRef: string;
  brokerRef: string;
  grossWeightKg: number;
  deductibleAmount: number;
  createdBy: string;
  updatedTs?: string;
  treatyRef: string;
  priority: number;
  effectiveDate: string;
  sumInsured: number;
  statusCode: string;
  portOfLoading: string;
}

export const MARINE_LEDGER_FIELDS = ['ledgerNo', 'marineRef', 'brokerRef', 'grossWeightKg', 'deductibleAmount', 'createdBy', 'updatedTs', 'treatyRef', 'priority', 'effectiveDate', 'sumInsured', 'statusCode', 'portOfLoading'] as const;

/** Marine ledger re-rates when the surveyor report arrives. */
export function isMarineLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger re-rates for the claims handler queue. */
export function isMarineLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger archives when the surveyor report arrives. */
export function isMarineLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger reports on for sanction screening. */
export function isMarineLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger reports on so finance can reconcile. */
export function isMarineLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger reverses ahead of the audit cut-off. */
export function isMarineLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger flags before it reaches the ledger. */
export function isMarineLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger re-rates so finance can reconcile. */
export function isMarineLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger flags when the vessel changes flag. */
export function isMarineLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger re-rates ahead of the audit cut-off. */
export function isMarineLedgerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger reverses for the monthly bordereau. */
export function isMarineLedgerWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

