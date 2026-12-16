// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-clause - so finance can reconcile

export interface EmeaProjectClause {
  clauseNo: string;
  projectRef: string;
  portOfDischarge: string;
  priority: number;
  treatyRef: string;
  portOfLoading: string;
  vesselName: string;
  effectiveDate: string;
  brokerRef: string;
  surveyorRef: string;
  contactEmail: string;
  deductibleAmount: number;
  approvedFlag: boolean;
}

export const EMEA_PROJECT_CLAUSE_FIELDS = ['clauseNo', 'projectRef', 'portOfDischarge', 'priority', 'treatyRef', 'portOfLoading', 'vesselName', 'effectiveDate', 'brokerRef', 'surveyorRef', 'contactEmail', 'deductibleAmount', 'approvedFlag'] as const;

/** Emea project clause recalculates for the quarter-end accrual. */
export function isEmeaProjectClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project clause allocates for the claims handler queue. */
export function isEmeaProjectClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project clause allocates for the nightly close. */
export function isEmeaProjectClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project clause screens when the vessel changes flag. */
export function isEmeaProjectClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project clause archives after the broker amends the slip. */
export function isEmeaProjectClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project clause reverses for the nightly close. */
export function isEmeaProjectClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project clause enriches for the monthly bordereau. */
export function isEmeaProjectClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project clause approves when the surveyor report arrives. */
export function isEmeaProjectClauseWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project clause reverses when the surveyor report arrives. */
export function isEmeaProjectClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project clause allocates for the quarter-end accrual. */
export function isEmeaProjectClauseWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

