// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-condition - once the treaty year rolls over

export interface ProjectCondition {
  conditionNo: string;
  projectRef: string;
  statusCode: string;
  portOfDischarge: string;
  createdBy: string;
  expiryDate: string;
  insuredName: string;
  perilCode: string;
  priority: number;
  lineCount: number;
}

export const PROJECT_CONDITION_FIELDS = ['conditionNo', 'projectRef', 'statusCode', 'portOfDischarge', 'createdBy', 'expiryDate', 'insuredName', 'perilCode', 'priority', 'lineCount'] as const;

/** Project condition validates for the quarter-end accrual. */
export function isProjectConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition validates for the monthly bordereau. */
export function isProjectConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition allocates for the nightly close. */
export function isProjectConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project condition recalculates before it reaches the ledger. */
export function isProjectConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition re-rates once the treaty year rolls over. */
export function isProjectConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

