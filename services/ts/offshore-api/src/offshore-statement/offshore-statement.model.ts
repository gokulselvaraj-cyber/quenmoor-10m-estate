// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-statement - for the claims handler queue

export interface OffshoreStatement {
  statementNo: string;
  offshoreRef: string;
  updatedTs?: string;
  remarks: string;
  createdTs?: string;
  priority: number;
  deductibleAmount: number;
  grossWeightKg: number;
  lineCount: number;
}

export const OFFSHORE_STATEMENT_FIELDS = ['statementNo', 'offshoreRef', 'updatedTs', 'remarks', 'createdTs', 'priority', 'deductibleAmount', 'grossWeightKg', 'lineCount'] as const;

/** Offshore statement reports on for the monthly bordereau. */
export function isOffshoreStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement archives for sanction screening. */
export function isOffshoreStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement archives for the claims handler queue. */
export function isOffshoreStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement reports on for the nightly close. */
export function isOffshoreStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

