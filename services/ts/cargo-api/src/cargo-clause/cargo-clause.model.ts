// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-clause - so finance can reconcile

export interface CargoClause {
  clauseNo: string;
  cargoRef: string;
  perilCode: string;
  voyageRef: string;
  surveyorRef: string;
  statusCode: string;
  insuredName: string;
  lineCount: number;
  approvedFlag: boolean;
  lienFlag: boolean;
  currencyCode: string;
  createdTs?: string;
  contactEmail: string;
}

export const CARGO_CLAUSE_FIELDS = ['clauseNo', 'cargoRef', 'perilCode', 'voyageRef', 'surveyorRef', 'statusCode', 'insuredName', 'lineCount', 'approvedFlag', 'lienFlag', 'currencyCode', 'createdTs', 'contactEmail'] as const;

/** Cargo clause recalculates for the claims handler queue. */
export function isCargoClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo clause reverses for the nightly close. */
export function isCargoClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo clause re-rates for the claims handler queue. */
export function isCargoClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

