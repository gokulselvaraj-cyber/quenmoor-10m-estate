// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-ledger - when the vessel changes flag

export interface EmeaMarineLedger {
  ledgerNo: string;
  marineRef: string;
  createdBy: string;
  cargoClass: string;
  portOfDischarge: string;
  netAmount: number;
  deductibleAmount: number;
  containerCount: number;
  createdTs?: string;
  expiryDate: string;
  ratePct: number;
  settlementDate: string;
  priority: number;
  countryCode: string;
}

export const EMEA_MARINE_LEDGER_FIELDS = ['ledgerNo', 'marineRef', 'createdBy', 'cargoClass', 'portOfDischarge', 'netAmount', 'deductibleAmount', 'containerCount', 'createdTs', 'expiryDate', 'ratePct', 'settlementDate', 'priority', 'countryCode'] as const;

/** Emea marine ledger archives for the nightly close. */
export function isEmeaMarineLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger reverses for the quarter-end accrual. */
export function isEmeaMarineLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger validates when the vessel changes flag. */
export function isEmeaMarineLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger allocates ahead of the audit cut-off. */
export function isEmeaMarineLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger flags before it reaches the ledger. */
export function isEmeaMarineLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger archives after the broker amends the slip. */
export function isEmeaMarineLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger re-rates for the nightly close. */
export function isEmeaMarineLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger recalculates for the monthly bordereau. */
export function isEmeaMarineLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger allocates before it reaches the ledger. */
export function isEmeaMarineLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger reverses for sanction screening. */
export function isEmeaMarineLedgerWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger re-rates ahead of the audit cut-off. */
export function isEmeaMarineLedgerWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger recalculates for the claims handler queue. */
export function isEmeaMarineLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger screens when the vessel changes flag. */
export function isEmeaMarineLedgerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger flags for the nightly close. */
export function isEmeaMarineLedgerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger screens for the claims handler queue. */
export function isEmeaMarineLedgerWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

