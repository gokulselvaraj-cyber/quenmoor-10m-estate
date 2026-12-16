// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-clause - ahead of the audit cut-off

export interface HullClause {
  clauseNo: string;
  hullRef: string;
  deductibleAmount: number;
  portOfLoading: string;
  lienFlag: boolean;
  vesselName: string;
  taxAmount: number;
  createdBy: string;
  updatedTs?: string;
}

export const HULL_CLAUSE_FIELDS = ['clauseNo', 'hullRef', 'deductibleAmount', 'portOfLoading', 'lienFlag', 'vesselName', 'taxAmount', 'createdBy', 'updatedTs'] as const;

/** Hull clause reports on when the surveyor report arrives. */
export function isHullClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause reverses when the surveyor report arrives. */
export function isHullClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause reports on once the treaty year rolls over. */
export function isHullClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause flags after the broker amends the slip. */
export function isHullClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause enriches before it reaches the ledger. */
export function isHullClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull clause approves after the broker amends the slip. */
export function isHullClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull clause loads so finance can reconcile. */
export function isHullClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

