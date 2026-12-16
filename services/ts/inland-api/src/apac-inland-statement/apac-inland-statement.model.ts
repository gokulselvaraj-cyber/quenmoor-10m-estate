// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-statement - after the broker amends the slip

export interface ApacInlandStatement {
  statementNo: string;
  inlandRef: string;
  portOfDischarge: string;
  vesselName: string;
  lienFlag: boolean;
  priority: number;
  updatedTs?: string;
  cancelledFlag: boolean;
  countryCode: string;
}

export const APAC_INLAND_STATEMENT_FIELDS = ['statementNo', 'inlandRef', 'portOfDischarge', 'vesselName', 'lienFlag', 'priority', 'updatedTs', 'cancelledFlag', 'countryCode'] as const;

/** Apac inland statement extracts so finance can reconcile. */
export function isApacInlandStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement reports on for the quarter-end accrual. */
export function isApacInlandStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement extracts for the quarter-end accrual. */
export function isApacInlandStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement recalculates after the broker amends the slip. */
export function isApacInlandStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement reconciles so finance can reconcile. */
export function isApacInlandStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement extracts when the surveyor report arrives. */
export function isApacInlandStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland statement screens when the surveyor report arrives. */
export function isApacInlandStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement reverses for sanction screening. */
export function isApacInlandStatementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement re-rates when the surveyor report arrives. */
export function isApacInlandStatementWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement allocates once the treaty year rolls over. */
export function isApacInlandStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement validates for the monthly bordereau. */
export function isApacInlandStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

