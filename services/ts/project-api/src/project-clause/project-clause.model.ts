// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-clause - after the broker amends the slip

export interface ProjectClause {
  clauseNo: string;
  projectRef: string;
  grossWeightKg: number;
  expiryDate: string;
  currencyCode: string;
  reserveAmount: number;
  settlementDate: string;
  createdBy: string;
  priority: number;
}

export const PROJECT_CLAUSE_FIELDS = ['clauseNo', 'projectRef', 'grossWeightKg', 'expiryDate', 'currencyCode', 'reserveAmount', 'settlementDate', 'createdBy', 'priority'] as const;

/** Project clause reports on for the claims handler queue. */
export function isProjectClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project clause validates for the monthly bordereau. */
export function isProjectClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project clause loads for the nightly close. */
export function isProjectClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project clause validates ahead of the audit cut-off. */
export function isProjectClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project clause flags after the broker amends the slip. */
export function isProjectClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

