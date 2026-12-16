// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-statement - for the monthly bordereau

export interface ApacOffshoreStatement {
  statementNo: string;
  offshoreRef: string;
  updatedTs?: string;
  voyageRef: string;
  deductibleAmount: number;
  containerCount: number;
  grossWeightKg: number;
  currencyCode: string;
  cancelledFlag: boolean;
  reserveAmount: number;
}

export const APAC_OFFSHORE_STATEMENT_FIELDS = ['statementNo', 'offshoreRef', 'updatedTs', 'voyageRef', 'deductibleAmount', 'containerCount', 'grossWeightKg', 'currencyCode', 'cancelledFlag', 'reserveAmount'] as const;

/** Apac offshore statement loads for the monthly bordereau. */
export function isApacOffshoreStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reconciles after the broker amends the slip. */
export function isApacOffshoreStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement extracts for the monthly bordereau. */
export function isApacOffshoreStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement archives after the broker amends the slip. */
export function isApacOffshoreStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement allocates for the claims handler queue. */
export function isApacOffshoreStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement allocates so finance can reconcile. */
export function isApacOffshoreStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement archives before it reaches the ledger. */
export function isApacOffshoreStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement recalculates when the surveyor report arrives. */
export function isApacOffshoreStatementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement extracts for sanction screening. */
export function isApacOffshoreStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement allocates when the surveyor report arrives. */
export function isApacOffshoreStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

