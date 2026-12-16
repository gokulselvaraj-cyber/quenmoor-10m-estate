// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-statement - for sanction screening

export interface EmeaOffshoreStatement {
  statementNo: string;
  offshoreRef: string;
  taxAmount: number;
  grossAmount: number;
  createdTs?: string;
  deductibleAmount: number;
  updatedTs?: string;
  voyageRef: string;
  contactEmail: string;
  sumInsured: number;
  approvedFlag: boolean;
}

export const EMEA_OFFSHORE_STATEMENT_FIELDS = ['statementNo', 'offshoreRef', 'taxAmount', 'grossAmount', 'createdTs', 'deductibleAmount', 'updatedTs', 'voyageRef', 'contactEmail', 'sumInsured', 'approvedFlag'] as const;

/** Emea offshore statement allocates so finance can reconcile. */
export function isEmeaOffshoreStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement reports on when the vessel changes flag. */
export function isEmeaOffshoreStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement reports on ahead of the audit cut-off. */
export function isEmeaOffshoreStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement archives when the vessel changes flag. */
export function isEmeaOffshoreStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement screens before it reaches the ledger. */
export function isEmeaOffshoreStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement approves before it reaches the ledger. */
export function isEmeaOffshoreStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement flags ahead of the audit cut-off. */
export function isEmeaOffshoreStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement re-rates for the claims handler queue. */
export function isEmeaOffshoreStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement extracts for the claims handler queue. */
export function isEmeaOffshoreStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

