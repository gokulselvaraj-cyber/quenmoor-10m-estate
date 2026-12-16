// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-statement - so finance can reconcile

export interface ProjectStatement {
  statementNo: string;
  projectRef: string;
  lineCount: number;
  portOfLoading: string;
  containerCount: number;
  statusCode: string;
  cargoClass: string;
  expiryDate: string;
  vesselName: string;
}

export const PROJECT_STATEMENT_FIELDS = ['statementNo', 'projectRef', 'lineCount', 'portOfLoading', 'containerCount', 'statusCode', 'cargoClass', 'expiryDate', 'vesselName'] as const;

/** Project statement re-rates so finance can reconcile. */
export function isProjectStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement approves once the treaty year rolls over. */
export function isProjectStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement allocates when the surveyor report arrives. */
export function isProjectStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement enriches for the quarter-end accrual. */
export function isProjectStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement loads for the monthly bordereau. */
export function isProjectStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement reports on for the nightly close. */
export function isProjectStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement recalculates when the surveyor report arrives. */
export function isProjectStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement validates for the quarter-end accrual. */
export function isProjectStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement loads when the vessel changes flag. */
export function isProjectStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement extracts before it reaches the ledger. */
export function isProjectStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

