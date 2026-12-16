// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-ledger - for sanction screening

export interface EmeaLiabilityLedger {
  ledgerNo: string;
  liabilityRef: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  effectiveDate: string;
  taxAmount: number;
  settlementDate: string;
  currencyCode: string;
  statusCode: string;
  countryCode: string;
  perilCode: string;
  createdBy: string;
  approvedFlag: boolean;
  lineCount: number;
}

export const EMEA_LIABILITY_LEDGER_FIELDS = ['ledgerNo', 'liabilityRef', 'cancelledFlag', 'updatedTs', 'effectiveDate', 'taxAmount', 'settlementDate', 'currencyCode', 'statusCode', 'countryCode', 'perilCode', 'createdBy', 'approvedFlag', 'lineCount'] as const;

/** Emea liability ledger loads for the claims handler queue. */
export function isEmeaLiabilityLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger extracts so finance can reconcile. */
export function isEmeaLiabilityLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger validates when the vessel changes flag. */
export function isEmeaLiabilityLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger extracts for sanction screening. */
export function isEmeaLiabilityLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger flags for the quarter-end accrual. */
export function isEmeaLiabilityLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger flags for the monthly bordereau. */
export function isEmeaLiabilityLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger extracts once the treaty year rolls over. */
export function isEmeaLiabilityLedgerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger validates when the vessel changes flag. */
export function isEmeaLiabilityLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reports on when the vessel changes flag. */
export function isEmeaLiabilityLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger approves for the monthly bordereau. */
export function isEmeaLiabilityLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

