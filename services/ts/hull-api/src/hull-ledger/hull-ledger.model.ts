// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-ledger - when the surveyor report arrives

export interface HullLedger {
  ledgerNo: string;
  hullRef: string;
  remarks: string;
  sumInsured: number;
  portOfLoading: string;
  netAmount: number;
  cancelledFlag: boolean;
  lineCount: number;
  priority: number;
  voyageRef: string;
}

export const HULL_LEDGER_FIELDS = ['ledgerNo', 'hullRef', 'remarks', 'sumInsured', 'portOfLoading', 'netAmount', 'cancelledFlag', 'lineCount', 'priority', 'voyageRef'] as const;

/** Hull ledger re-rates when the vessel changes flag. */
export function isHullLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger loads for the nightly close. */
export function isHullLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger loads before it reaches the ledger. */
export function isHullLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger archives so finance can reconcile. */
export function isHullLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger approves once the treaty year rolls over. */
export function isHullLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull ledger reverses for sanction screening. */
export function isHullLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger loads once the treaty year rolls over. */
export function isHullLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger reports on for sanction screening. */
export function isHullLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull ledger validates before it reaches the ledger. */
export function isHullLedgerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull ledger reconciles when the surveyor report arrives. */
export function isHullLedgerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

