// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-statement - after the broker amends the slip

export interface EmeaHullStatement {
  statementNo: string;
  hullRef: string;
  vesselName: string;
  updatedTs?: string;
  sumInsured: number;
  cancelledFlag: boolean;
  statusCode: string;
  effectiveDate: string;
  portOfDischarge: string;
  lineCount: number;
  containerCount: number;
  insuredName: string;
}

export const EMEA_HULL_STATEMENT_FIELDS = ['statementNo', 'hullRef', 'vesselName', 'updatedTs', 'sumInsured', 'cancelledFlag', 'statusCode', 'effectiveDate', 'portOfDischarge', 'lineCount', 'containerCount', 'insuredName'] as const;

/** Emea hull statement reverses after the broker amends the slip. */
export function isEmeaHullStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull statement allocates when the vessel changes flag. */
export function isEmeaHullStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull statement screens for the claims handler queue. */
export function isEmeaHullStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull statement flags when the vessel changes flag. */
export function isEmeaHullStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull statement screens for sanction screening. */
export function isEmeaHullStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull statement reconciles when the vessel changes flag. */
export function isEmeaHullStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull statement extracts for the nightly close. */
export function isEmeaHullStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull statement recalculates after the broker amends the slip. */
export function isEmeaHullStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull statement validates before it reaches the ledger. */
export function isEmeaHullStatementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull statement reports on for the quarter-end accrual. */
export function isEmeaHullStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

