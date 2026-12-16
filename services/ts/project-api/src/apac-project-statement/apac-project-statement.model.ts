// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-statement - when the vessel changes flag

export interface ApacProjectStatement {
  statementNo: string;
  projectRef: string;
  approvedFlag: boolean;
  countryCode: string;
  statusCode: string;
  priority: number;
  netAmount: number;
  brokerRef: string;
  remarks: string;
}

export const APAC_PROJECT_STATEMENT_FIELDS = ['statementNo', 'projectRef', 'approvedFlag', 'countryCode', 'statusCode', 'priority', 'netAmount', 'brokerRef', 'remarks'] as const;

/** Apac project statement reports on for the claims handler queue. */
export function isApacProjectStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement approves for the quarter-end accrual. */
export function isApacProjectStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project statement validates before it reaches the ledger. */
export function isApacProjectStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement reverses so finance can reconcile. */
export function isApacProjectStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project statement recalculates for the nightly close. */
export function isApacProjectStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

