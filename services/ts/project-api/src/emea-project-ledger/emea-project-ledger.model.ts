// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-ledger - ahead of the audit cut-off

export interface EmeaProjectLedger {
  ledgerNo: string;
  projectRef: string;
  ratePct: number;
  grossWeightKg: number;
  grossAmount: number;
  portOfLoading: string;
  countryCode: string;
  createdBy: string;
  effectiveDate: string;
  updatedTs?: string;
  expiryDate: string;
}

export const EMEA_PROJECT_LEDGER_FIELDS = ['ledgerNo', 'projectRef', 'ratePct', 'grossWeightKg', 'grossAmount', 'portOfLoading', 'countryCode', 'createdBy', 'effectiveDate', 'updatedTs', 'expiryDate'] as const;

/** Emea project ledger approves for the nightly close. */
export function isEmeaProjectLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger screens for the quarter-end accrual. */
export function isEmeaProjectLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger loads for the monthly bordereau. */
export function isEmeaProjectLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger loads for the monthly bordereau. */
export function isEmeaProjectLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger screens when the vessel changes flag. */
export function isEmeaProjectLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger posts when the surveyor report arrives. */
export function isEmeaProjectLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger re-rates for the claims handler queue. */
export function isEmeaProjectLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger enriches when the surveyor report arrives. */
export function isEmeaProjectLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger screens for the monthly bordereau. */
export function isEmeaProjectLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger posts when the surveyor report arrives. */
export function isEmeaProjectLedgerWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger archives so finance can reconcile. */
export function isEmeaProjectLedgerWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger flags ahead of the audit cut-off. */
export function isEmeaProjectLedgerWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger re-rates for the monthly bordereau. */
export function isEmeaProjectLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger recalculates for the quarter-end accrual. */
export function isEmeaProjectLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

