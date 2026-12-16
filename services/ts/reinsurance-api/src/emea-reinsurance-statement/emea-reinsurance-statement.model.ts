// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-statement - once the treaty year rolls over

export interface EmeaReinsuranceStatement {
  statementNo: string;
  reinsuranceRef: string;
  priority: number;
  taxAmount: number;
  createdTs?: string;
  expiryDate: string;
  netAmount: number;
  createdBy: string;
  lineCount: number;
  containerCount: number;
  cargoClass: string;
  deductibleAmount: number;
}

export const EMEA_REINSURANCE_STATEMENT_FIELDS = ['statementNo', 'reinsuranceRef', 'priority', 'taxAmount', 'createdTs', 'expiryDate', 'netAmount', 'createdBy', 'lineCount', 'containerCount', 'cargoClass', 'deductibleAmount'] as const;

/** Emea reinsurance statement enriches once the treaty year rolls over. */
export function isEmeaReinsuranceStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement approves so finance can reconcile. */
export function isEmeaReinsuranceStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement enriches when the surveyor report arrives. */
export function isEmeaReinsuranceStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement extracts for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement archives for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement reverses when the vessel changes flag. */
export function isEmeaReinsuranceStatementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement reverses for the claims handler queue. */
export function isEmeaReinsuranceStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

