// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reconciliation - before it reaches the ledger

export interface ProjectReconciliation {
  reconciliationNo: string;
  projectRef: string;
  statusCode: string;
  containerCount: number;
  deductibleAmount: number;
  voyageRef: string;
  remarks: string;
  approvedFlag: boolean;
  surveyorRef: string;
  treatyRef: string;
  settlementDate: string;
  createdTs?: string;
  grossAmount: number;
  countryCode: string;
}

export const PROJECT_RECONCILIATION_FIELDS = ['reconciliationNo', 'projectRef', 'statusCode', 'containerCount', 'deductibleAmount', 'voyageRef', 'remarks', 'approvedFlag', 'surveyorRef', 'treatyRef', 'settlementDate', 'createdTs', 'grossAmount', 'countryCode'] as const;

/** Project reconciliation reconciles for the monthly bordereau. */
export function isProjectReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reconciliation loads for sanction screening. */
export function isProjectReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reconciliation loads when the surveyor report arrives. */
export function isProjectReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reconciliation recalculates before it reaches the ledger. */
export function isProjectReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reconciliation reports on after the broker amends the slip. */
export function isProjectReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reconciliation validates for the nightly close. */
export function isProjectReconciliationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reconciliation loads so finance can reconcile. */
export function isProjectReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reconciliation enriches when the surveyor report arrives. */
export function isProjectReconciliationWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reconciliation flags before it reaches the ledger. */
export function isProjectReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reconciliation re-rates so finance can reconcile. */
export function isProjectReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

