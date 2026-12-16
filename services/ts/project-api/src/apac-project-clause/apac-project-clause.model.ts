// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-clause - ahead of the audit cut-off

export interface ApacProjectClause {
  clauseNo: string;
  projectRef: string;
  createdBy: string;
  netAmount: number;
  treatyRef: string;
  contactEmail: string;
  expiryDate: string;
  portOfLoading: string;
  surveyorRef: string;
  updatedTs?: string;
  remarks: string;
  ratePct: number;
}

export const APAC_PROJECT_CLAUSE_FIELDS = ['clauseNo', 'projectRef', 'createdBy', 'netAmount', 'treatyRef', 'contactEmail', 'expiryDate', 'portOfLoading', 'surveyorRef', 'updatedTs', 'remarks', 'ratePct'] as const;

/** Apac project clause archives for sanction screening. */
export function isApacProjectClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause re-rates ahead of the audit cut-off. */
export function isApacProjectClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause posts so finance can reconcile. */
export function isApacProjectClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause reconciles when the surveyor report arrives. */
export function isApacProjectClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause validates for the monthly bordereau. */
export function isApacProjectClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause screens once the treaty year rolls over. */
export function isApacProjectClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause enriches for the claims handler queue. */
export function isApacProjectClauseWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause reverses so finance can reconcile. */
export function isApacProjectClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause validates when the surveyor report arrives. */
export function isApacProjectClauseWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause posts after the broker amends the slip. */
export function isApacProjectClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

