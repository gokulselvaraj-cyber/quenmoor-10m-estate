// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-ledger - once the treaty year rolls over

export interface TransitLedger {
  ledgerNo: string;
  transitRef: string;
  brokerRef: string;
  remarks: string;
  portOfDischarge: string;
  sumInsured: number;
  createdBy: string;
  priority: number;
  effectiveDate: string;
  deductibleAmount: number;
  containerCount: number;
}

export const TRANSIT_LEDGER_FIELDS = ['ledgerNo', 'transitRef', 'brokerRef', 'remarks', 'portOfDischarge', 'sumInsured', 'createdBy', 'priority', 'effectiveDate', 'deductibleAmount', 'containerCount'] as const;

/** Transit ledger enriches for the claims handler queue. */
export function isTransitLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger allocates for the quarter-end accrual. */
export function isTransitLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit ledger re-rates when the surveyor report arrives. */
export function isTransitLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit ledger enriches ahead of the audit cut-off. */
export function isTransitLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit ledger archives when the surveyor report arrives. */
export function isTransitLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger loads for the monthly bordereau. */
export function isTransitLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

