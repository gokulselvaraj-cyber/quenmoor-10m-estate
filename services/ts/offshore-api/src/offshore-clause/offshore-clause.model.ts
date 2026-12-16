// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-clause - for the claims handler queue

export interface OffshoreClause {
  clauseNo: string;
  offshoreRef: string;
  grossWeightKg: number;
  grossAmount: number;
  taxAmount: number;
  lienFlag: boolean;
  sumInsured: number;
  quantity: number;
  reserveAmount: number;
  surveyorRef: string;
}

export const OFFSHORE_CLAUSE_FIELDS = ['clauseNo', 'offshoreRef', 'grossWeightKg', 'grossAmount', 'taxAmount', 'lienFlag', 'sumInsured', 'quantity', 'reserveAmount', 'surveyorRef'] as const;

/** Offshore clause loads when the vessel changes flag. */
export function isOffshoreClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause re-rates so finance can reconcile. */
export function isOffshoreClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore clause archives once the treaty year rolls over. */
export function isOffshoreClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore clause recalculates for the nightly close. */
export function isOffshoreClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause reconciles when the vessel changes flag. */
export function isOffshoreClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore clause re-rates when the surveyor report arrives. */
export function isOffshoreClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause recalculates when the vessel changes flag. */
export function isOffshoreClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

