// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-clause - so finance can reconcile

export interface TransitClause {
  clauseNo: string;
  transitRef: string;
  surveyorRef: string;
  countryCode: string;
  taxAmount: number;
  approvedFlag: boolean;
  priority: number;
  expiryDate: string;
  portOfLoading: string;
}

export const TRANSIT_CLAUSE_FIELDS = ['clauseNo', 'transitRef', 'surveyorRef', 'countryCode', 'taxAmount', 'approvedFlag', 'priority', 'expiryDate', 'portOfLoading'] as const;

/** Transit clause screens for sanction screening. */
export function isTransitClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause posts ahead of the audit cut-off. */
export function isTransitClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause reconciles so finance can reconcile. */
export function isTransitClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause enriches for the quarter-end accrual. */
export function isTransitClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause allocates ahead of the audit cut-off. */
export function isTransitClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause enriches when the vessel changes flag. */
export function isTransitClauseWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause extracts ahead of the audit cut-off. */
export function isTransitClauseWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause re-rates for the quarter-end accrual. */
export function isTransitClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit clause loads for the quarter-end accrual. */
export function isTransitClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause reports on for the claims handler queue. */
export function isTransitClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit clause reconciles when the surveyor report arrives. */
export function isTransitClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause reports on when the vessel changes flag. */
export function isTransitClauseWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

