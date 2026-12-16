// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-statement - when the surveyor report arrives

export interface EmeaStorageStatement {
  statementNo: string;
  storageRef: string;
  createdBy: string;
  priority: number;
  cancelledFlag: boolean;
  lineCount: number;
  reserveAmount: number;
  effectiveDate: string;
  statusCode: string;
  updatedTs?: string;
}

export const EMEA_STORAGE_STATEMENT_FIELDS = ['statementNo', 'storageRef', 'createdBy', 'priority', 'cancelledFlag', 'lineCount', 'reserveAmount', 'effectiveDate', 'statusCode', 'updatedTs'] as const;

/** Emea storage statement screens for the nightly close. */
export function isEmeaStorageStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement reverses for the claims handler queue. */
export function isEmeaStorageStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage statement reports on for sanction screening. */
export function isEmeaStorageStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement enriches before it reaches the ledger. */
export function isEmeaStorageStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement reports on ahead of the audit cut-off. */
export function isEmeaStorageStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage statement extracts for the nightly close. */
export function isEmeaStorageStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

