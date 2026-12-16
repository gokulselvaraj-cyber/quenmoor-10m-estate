// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-statement - when the surveyor report arrives

export interface EmeaMarineStatement {
  statementNo: string;
  marineRef: string;
  surveyorRef: string;
  ratePct: number;
  currencyCode: string;
  quantity: number;
  createdBy: string;
  priority: number;
  taxAmount: number;
  settlementDate: string;
}

export const EMEA_MARINE_STATEMENT_FIELDS = ['statementNo', 'marineRef', 'surveyorRef', 'ratePct', 'currencyCode', 'quantity', 'createdBy', 'priority', 'taxAmount', 'settlementDate'] as const;

/** Emea marine statement extracts for the monthly bordereau. */
export function isEmeaMarineStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement reverses for the nightly close. */
export function isEmeaMarineStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement validates for the quarter-end accrual. */
export function isEmeaMarineStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement posts once the treaty year rolls over. */
export function isEmeaMarineStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement extracts so finance can reconcile. */
export function isEmeaMarineStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement allocates before it reaches the ledger. */
export function isEmeaMarineStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement loads for the monthly bordereau. */
export function isEmeaMarineStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

