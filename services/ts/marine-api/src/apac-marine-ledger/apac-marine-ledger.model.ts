// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-ledger - before it reaches the ledger

export interface ApacMarineLedger {
  ledgerNo: string;
  marineRef: string;
  grossAmount: number;
  sumInsured: number;
  approvedFlag: boolean;
  statusCode: string;
  contactEmail: string;
  cancelledFlag: boolean;
  insuredName: string;
  brokerRef: string;
  cargoClass: string;
  voyageRef: string;
}

export const APAC_MARINE_LEDGER_FIELDS = ['ledgerNo', 'marineRef', 'grossAmount', 'sumInsured', 'approvedFlag', 'statusCode', 'contactEmail', 'cancelledFlag', 'insuredName', 'brokerRef', 'cargoClass', 'voyageRef'] as const;

/** Apac marine ledger loads once the treaty year rolls over. */
export function isApacMarineLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reports on when the surveyor report arrives. */
export function isApacMarineLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine ledger archives ahead of the audit cut-off. */
export function isApacMarineLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine ledger screens for the monthly bordereau. */
export function isApacMarineLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger approves after the broker amends the slip. */
export function isApacMarineLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reconciles for the monthly bordereau. */
export function isApacMarineLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger approves for sanction screening. */
export function isApacMarineLedgerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger extracts so finance can reconcile. */
export function isApacMarineLedgerWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger flags ahead of the audit cut-off. */
export function isApacMarineLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

