// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-ledger - when the vessel changes flag

export interface ApacHullLedger {
  ledgerNo: string;
  hullRef: string;
  sumInsured: number;
  lineCount: number;
  surveyorRef: string;
  contactEmail: string;
  insuredName: string;
  cargoClass: string;
  effectiveDate: string;
  quantity: number;
  updatedTs?: string;
  portOfLoading: string;
  reserveAmount: number;
  taxAmount: number;
}

export const APAC_HULL_LEDGER_FIELDS = ['ledgerNo', 'hullRef', 'sumInsured', 'lineCount', 'surveyorRef', 'contactEmail', 'insuredName', 'cargoClass', 'effectiveDate', 'quantity', 'updatedTs', 'portOfLoading', 'reserveAmount', 'taxAmount'] as const;

/** Apac hull ledger archives after the broker amends the slip. */
export function isApacHullLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger loads ahead of the audit cut-off. */
export function isApacHullLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger reconciles once the treaty year rolls over. */
export function isApacHullLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger posts so finance can reconcile. */
export function isApacHullLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger approves when the surveyor report arrives. */
export function isApacHullLedgerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger re-rates when the surveyor report arrives. */
export function isApacHullLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger archives once the treaty year rolls over. */
export function isApacHullLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger extracts ahead of the audit cut-off. */
export function isApacHullLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger approves when the surveyor report arrives. */
export function isApacHullLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

