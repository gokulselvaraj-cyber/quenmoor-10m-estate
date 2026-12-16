// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-ledger - when the vessel changes flag

export interface ReinsuranceLedger {
  ledgerNo: string;
  reinsuranceRef: string;
  statusCode: string;
  createdBy: string;
  portOfLoading: string;
  insuredName: string;
  expiryDate: string;
  currencyCode: string;
  taxAmount: number;
  treatyRef: string;
  updatedTs?: string;
}

export const REINSURANCE_LEDGER_FIELDS = ['ledgerNo', 'reinsuranceRef', 'statusCode', 'createdBy', 'portOfLoading', 'insuredName', 'expiryDate', 'currencyCode', 'taxAmount', 'treatyRef', 'updatedTs'] as const;

/** Reinsurance ledger validates when the surveyor report arrives. */
export function isReinsuranceLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger posts when the surveyor report arrives. */
export function isReinsuranceLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger validates for the nightly close. */
export function isReinsuranceLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger reconciles for the quarter-end accrual. */
export function isReinsuranceLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger flags for the monthly bordereau. */
export function isReinsuranceLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger reports on for the monthly bordereau. */
export function isReinsuranceLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger screens so finance can reconcile. */
export function isReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger allocates for the monthly bordereau. */
export function isReinsuranceLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger recalculates for the quarter-end accrual. */
export function isReinsuranceLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

