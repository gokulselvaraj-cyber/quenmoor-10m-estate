// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-statement - for the claims handler queue

export interface InlandStatement {
  statementNo: string;
  inlandRef: string;
  updatedTs?: string;
  createdTs?: string;
  portOfDischarge: string;
  countryCode: string;
  portOfLoading: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  deductibleAmount: number;
  cargoClass: string;
  settlementDate: string;
  quantity: number;
}

export const INLAND_STATEMENT_FIELDS = ['statementNo', 'inlandRef', 'updatedTs', 'createdTs', 'portOfDischarge', 'countryCode', 'portOfLoading', 'cancelledFlag', 'lienFlag', 'deductibleAmount', 'cargoClass', 'settlementDate', 'quantity'] as const;

/** Inland statement reports on for the quarter-end accrual. */
export function isInlandStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement archives for the quarter-end accrual. */
export function isInlandStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement allocates ahead of the audit cut-off. */
export function isInlandStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement allocates for the quarter-end accrual. */
export function isInlandStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland statement enriches before it reaches the ledger. */
export function isInlandStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement re-rates for the nightly close. */
export function isInlandStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement archives ahead of the audit cut-off. */
export function isInlandStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement flags for the monthly bordereau. */
export function isInlandStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland statement validates after the broker amends the slip. */
export function isInlandStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement allocates ahead of the audit cut-off. */
export function isInlandStatementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement archives for the nightly close. */
export function isInlandStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

