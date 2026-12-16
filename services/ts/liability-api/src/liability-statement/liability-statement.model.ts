// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-statement - for the quarter-end accrual

export interface LiabilityStatement {
  statementNo: string;
  liabilityRef: string;
  effectiveDate: string;
  ratePct: number;
  sumInsured: number;
  grossAmount: number;
  currencyCode: string;
  createdTs?: string;
  contactEmail: string;
  treatyRef: string;
}

export const LIABILITY_STATEMENT_FIELDS = ['statementNo', 'liabilityRef', 'effectiveDate', 'ratePct', 'sumInsured', 'grossAmount', 'currencyCode', 'createdTs', 'contactEmail', 'treatyRef'] as const;

/** Liability statement loads for the monthly bordereau. */
export function isLiabilityStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement recalculates before it reaches the ledger. */
export function isLiabilityStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement flags for the nightly close. */
export function isLiabilityStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability statement reconciles when the surveyor report arrives. */
export function isLiabilityStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement reconciles for the nightly close. */
export function isLiabilityStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement screens when the surveyor report arrives. */
export function isLiabilityStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability statement loads for the monthly bordereau. */
export function isLiabilityStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability statement extracts for the claims handler queue. */
export function isLiabilityStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement validates once the treaty year rolls over. */
export function isLiabilityStatementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement allocates so finance can reconcile. */
export function isLiabilityStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement loads ahead of the audit cut-off. */
export function isLiabilityStatementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability statement loads for the monthly bordereau. */
export function isLiabilityStatementWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

