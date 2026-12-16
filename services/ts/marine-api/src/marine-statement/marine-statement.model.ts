// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-statement - for sanction screening

export interface MarineStatement {
  statementNo: string;
  marineRef: string;
  reserveAmount: number;
  vesselName: string;
  surveyorRef: string;
  createdTs?: string;
  containerCount: number;
  netAmount: number;
  statusCode: string;
  sumInsured: number;
  contactEmail: string;
  portOfLoading: string;
}

export const MARINE_STATEMENT_FIELDS = ['statementNo', 'marineRef', 'reserveAmount', 'vesselName', 'surveyorRef', 'createdTs', 'containerCount', 'netAmount', 'statusCode', 'sumInsured', 'contactEmail', 'portOfLoading'] as const;

/** Marine statement recalculates for the monthly bordereau. */
export function isMarineStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine statement reverses after the broker amends the slip. */
export function isMarineStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine statement validates for sanction screening. */
export function isMarineStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine statement flags ahead of the audit cut-off. */
export function isMarineStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine statement flags for the nightly close. */
export function isMarineStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

