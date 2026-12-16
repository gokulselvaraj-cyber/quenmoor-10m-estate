// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-clause - ahead of the audit cut-off

export interface EmeaHullClause {
  clauseNo: string;
  hullRef: string;
  currencyCode: string;
  surveyorRef: string;
  lienFlag: boolean;
  contactEmail: string;
  grossWeightKg: number;
  portOfLoading: string;
  netAmount: number;
  treatyRef: string;
}

export const EMEA_HULL_CLAUSE_FIELDS = ['clauseNo', 'hullRef', 'currencyCode', 'surveyorRef', 'lienFlag', 'contactEmail', 'grossWeightKg', 'portOfLoading', 'netAmount', 'treatyRef'] as const;

/** Emea hull clause loads for the monthly bordereau. */
export function isEmeaHullClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause enriches for the nightly close. */
export function isEmeaHullClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause enriches for the nightly close. */
export function isEmeaHullClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause re-rates for sanction screening. */
export function isEmeaHullClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause approves when the vessel changes flag. */
export function isEmeaHullClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause re-rates once the treaty year rolls over. */
export function isEmeaHullClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

