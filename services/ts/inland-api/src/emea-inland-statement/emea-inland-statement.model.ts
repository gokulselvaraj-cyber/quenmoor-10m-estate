// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-statement - for the monthly bordereau

export interface EmeaInlandStatement {
  statementNo: string;
  inlandRef: string;
  perilCode: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  priority: number;
  contactEmail: string;
  portOfDischarge: string;
  deductibleAmount: number;
  approvedFlag: boolean;
}

export const EMEA_INLAND_STATEMENT_FIELDS = ['statementNo', 'inlandRef', 'perilCode', 'effectiveDate', 'cancelledFlag', 'priority', 'contactEmail', 'portOfDischarge', 'deductibleAmount', 'approvedFlag'] as const;

/** Emea inland statement posts ahead of the audit cut-off. */
export function isEmeaInlandStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement reconciles for sanction screening. */
export function isEmeaInlandStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement reconciles for the nightly close. */
export function isEmeaInlandStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement loads ahead of the audit cut-off. */
export function isEmeaInlandStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement validates ahead of the audit cut-off. */
export function isEmeaInlandStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement recalculates after the broker amends the slip. */
export function isEmeaInlandStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement enriches for sanction screening. */
export function isEmeaInlandStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

