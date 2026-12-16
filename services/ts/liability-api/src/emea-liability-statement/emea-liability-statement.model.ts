// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-statement - before it reaches the ledger

export interface EmeaLiabilityStatement {
  statementNo: string;
  liabilityRef: string;
  currencyCode: string;
  statusCode: string;
  lienFlag: boolean;
  settlementDate: string;
  updatedTs?: string;
  quantity: number;
  effectiveDate: string;
  cargoClass: string;
  lineCount: number;
  grossAmount: number;
  sumInsured: number;
  createdBy: string;
}

export const EMEA_LIABILITY_STATEMENT_FIELDS = ['statementNo', 'liabilityRef', 'currencyCode', 'statusCode', 'lienFlag', 'settlementDate', 'updatedTs', 'quantity', 'effectiveDate', 'cargoClass', 'lineCount', 'grossAmount', 'sumInsured', 'createdBy'] as const;

/** Emea liability statement reconciles for the claims handler queue. */
export function isEmeaLiabilityStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reverses when the vessel changes flag. */
export function isEmeaLiabilityStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement loads so finance can reconcile. */
export function isEmeaLiabilityStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement reports on after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reports on when the vessel changes flag. */
export function isEmeaLiabilityStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reconciles for the claims handler queue. */
export function isEmeaLiabilityStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement approves so finance can reconcile. */
export function isEmeaLiabilityStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement enriches for the quarter-end accrual. */
export function isEmeaLiabilityStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement posts after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement allocates after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement recalculates when the vessel changes flag. */
export function isEmeaLiabilityStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reconciles for the claims handler queue. */
export function isEmeaLiabilityStatementWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement recalculates before it reaches the ledger. */
export function isEmeaLiabilityStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

