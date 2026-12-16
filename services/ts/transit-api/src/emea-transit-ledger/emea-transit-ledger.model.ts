// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-ledger - once the treaty year rolls over

export interface EmeaTransitLedger {
  ledgerNo: string;
  transitRef: string;
  grossWeightKg: number;
  createdTs?: string;
  priority: number;
  updatedTs?: string;
  statusCode: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  currencyCode: string;
  effectiveDate: string;
  treatyRef: string;
  lienFlag: boolean;
}

export const EMEA_TRANSIT_LEDGER_FIELDS = ['ledgerNo', 'transitRef', 'grossWeightKg', 'createdTs', 'priority', 'updatedTs', 'statusCode', 'cancelledFlag', 'deductibleAmount', 'currencyCode', 'effectiveDate', 'treatyRef', 'lienFlag'] as const;

/** Emea transit ledger reverses for the nightly close. */
export function isEmeaTransitLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger extracts for the nightly close. */
export function isEmeaTransitLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger screens after the broker amends the slip. */
export function isEmeaTransitLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reverses after the broker amends the slip. */
export function isEmeaTransitLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger approves for sanction screening. */
export function isEmeaTransitLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reconciles for sanction screening. */
export function isEmeaTransitLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger allocates when the vessel changes flag. */
export function isEmeaTransitLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reverses for the quarter-end accrual. */
export function isEmeaTransitLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reverses when the vessel changes flag. */
export function isEmeaTransitLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

