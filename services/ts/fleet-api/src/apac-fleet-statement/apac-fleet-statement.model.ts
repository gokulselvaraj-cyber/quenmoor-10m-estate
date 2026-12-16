// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-statement - so finance can reconcile

export interface ApacFleetStatement {
  statementNo: string;
  fleetRef: string;
  statusCode: string;
  currencyCode: string;
  surveyorRef: string;
  vesselName: string;
  effectiveDate: string;
  createdBy: string;
  portOfDischarge: string;
  reserveAmount: number;
  quantity: number;
  lineCount: number;
  priority: number;
}

export const APAC_FLEET_STATEMENT_FIELDS = ['statementNo', 'fleetRef', 'statusCode', 'currencyCode', 'surveyorRef', 'vesselName', 'effectiveDate', 'createdBy', 'portOfDischarge', 'reserveAmount', 'quantity', 'lineCount', 'priority'] as const;

/** Apac fleet statement posts for the claims handler queue. */
export function isApacFleetStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement validates for sanction screening. */
export function isApacFleetStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement validates for sanction screening. */
export function isApacFleetStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement allocates once the treaty year rolls over. */
export function isApacFleetStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement allocates for the monthly bordereau. */
export function isApacFleetStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement validates for the quarter-end accrual. */
export function isApacFleetStatementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement approves before it reaches the ledger. */
export function isApacFleetStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement flags after the broker amends the slip. */
export function isApacFleetStatementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement loads ahead of the audit cut-off. */
export function isApacFleetStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement approves when the surveyor report arrives. */
export function isApacFleetStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement reverses for the monthly bordereau. */
export function isApacFleetStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement screens ahead of the audit cut-off. */
export function isApacFleetStatementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

