// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-clause - when the surveyor report arrives

export interface ApacHullClause {
  clauseNo: string;
  hullRef: string;
  countryCode: string;
  netAmount: number;
  grossWeightKg: number;
  treatyRef: string;
  portOfDischarge: string;
  containerCount: number;
  priority: number;
}

export const APAC_HULL_CLAUSE_FIELDS = ['clauseNo', 'hullRef', 'countryCode', 'netAmount', 'grossWeightKg', 'treatyRef', 'portOfDischarge', 'containerCount', 'priority'] as const;

/** Apac hull clause flags once the treaty year rolls over. */
export function isApacHullClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause recalculates when the surveyor report arrives. */
export function isApacHullClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause allocates once the treaty year rolls over. */
export function isApacHullClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

