// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-ledger - for the nightly close

export interface OffshoreLedger {
  ledgerNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  deductibleAmount: number;
  reserveAmount: number;
  cargoClass: string;
  containerCount: number;
  brokerRef: string;
  updatedTs?: string;
  priority: number;
  insuredName: string;
}

export const OFFSHORE_LEDGER_FIELDS = ['ledgerNo', 'offshoreRef', 'lienFlag', 'deductibleAmount', 'reserveAmount', 'cargoClass', 'containerCount', 'brokerRef', 'updatedTs', 'priority', 'insuredName'] as const;

/** Offshore ledger re-rates for the monthly bordereau. */
export function isOffshoreLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger reconciles so finance can reconcile. */
export function isOffshoreLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore ledger re-rates when the surveyor report arrives. */
export function isOffshoreLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore ledger reconciles for the quarter-end accrual. */
export function isOffshoreLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore ledger screens once the treaty year rolls over. */
export function isOffshoreLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore ledger posts after the broker amends the slip. */
export function isOffshoreLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore ledger archives for the monthly bordereau. */
export function isOffshoreLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore ledger recalculates for the quarter-end accrual. */
export function isOffshoreLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger allocates when the surveyor report arrives. */
export function isOffshoreLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

