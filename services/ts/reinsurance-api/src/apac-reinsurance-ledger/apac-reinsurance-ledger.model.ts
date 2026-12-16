// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-ledger - when the surveyor report arrives

export interface ApacReinsuranceLedger {
  ledgerNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  currencyCode: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  netAmount: number;
  treatyRef: string;
  surveyorRef: string;
  priority: number;
  grossWeightKg: number;
}

export const APAC_REINSURANCE_LEDGER_FIELDS = ['ledgerNo', 'reinsuranceRef', 'lienFlag', 'currencyCode', 'reserveAmount', 'cancelledFlag', 'netAmount', 'treatyRef', 'surveyorRef', 'priority', 'grossWeightKg'] as const;

/** Apac reinsurance ledger archives ahead of the audit cut-off. */
export function isApacReinsuranceLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger validates when the surveyor report arrives. */
export function isApacReinsuranceLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger archives so finance can reconcile. */
export function isApacReinsuranceLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reverses once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger posts once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger enriches for the claims handler queue. */
export function isApacReinsuranceLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reconciles when the vessel changes flag. */
export function isApacReinsuranceLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

