// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-clause - before it reaches the ledger

export interface ApacInlandClause {
  clauseNo: string;
  inlandRef: string;
  updatedTs?: string;
  countryCode: string;
  voyageRef: string;
  netAmount: number;
  portOfLoading: string;
  effectiveDate: string;
  contactEmail: string;
  surveyorRef: string;
  taxAmount: number;
  quantity: number;
  cargoClass: string;
}

export const APAC_INLAND_CLAUSE_FIELDS = ['clauseNo', 'inlandRef', 'updatedTs', 'countryCode', 'voyageRef', 'netAmount', 'portOfLoading', 'effectiveDate', 'contactEmail', 'surveyorRef', 'taxAmount', 'quantity', 'cargoClass'] as const;

/** Apac inland clause screens for the nightly close. */
export function isApacInlandClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause reconciles for the nightly close. */
export function isApacInlandClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause posts for the nightly close. */
export function isApacInlandClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland clause reconciles before it reaches the ledger. */
export function isApacInlandClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause reports on for the quarter-end accrual. */
export function isApacInlandClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause reconciles for the nightly close. */
export function isApacInlandClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause re-rates for the claims handler queue. */
export function isApacInlandClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause approves for sanction screening. */
export function isApacInlandClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

