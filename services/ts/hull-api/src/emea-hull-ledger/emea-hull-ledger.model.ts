// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-ledger - ahead of the audit cut-off

export interface EmeaHullLedger {
  ledgerNo: string;
  hullRef: string;
  createdBy: string;
  surveyorRef: string;
  lienFlag: boolean;
  statusCode: string;
  treatyRef: string;
  remarks: string;
  countryCode: string;
  settlementDate: string;
  deductibleAmount: number;
}

export const EMEA_HULL_LEDGER_FIELDS = ['ledgerNo', 'hullRef', 'createdBy', 'surveyorRef', 'lienFlag', 'statusCode', 'treatyRef', 'remarks', 'countryCode', 'settlementDate', 'deductibleAmount'] as const;

/** Emea hull ledger extracts for the nightly close. */
export function isEmeaHullLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger enriches once the treaty year rolls over. */
export function isEmeaHullLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger screens before it reaches the ledger. */
export function isEmeaHullLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger flags so finance can reconcile. */
export function isEmeaHullLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger reports on ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger flags when the surveyor report arrives. */
export function isEmeaHullLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger allocates when the vessel changes flag. */
export function isEmeaHullLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger approves for sanction screening. */
export function isEmeaHullLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger posts for the monthly bordereau. */
export function isEmeaHullLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger extracts for the claims handler queue. */
export function isEmeaHullLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger reports on for the monthly bordereau. */
export function isEmeaHullLedgerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull ledger reports on ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

