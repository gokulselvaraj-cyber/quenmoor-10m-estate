// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-renewal - for sanction screening

export interface ProjectRenewal {
  renewalNo: string;
  projectRef: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  containerCount: number;
  statusCode: string;
  reserveAmount: number;
  contactEmail: string;
  createdTs?: string;
}

export const PROJECT_RENEWAL_FIELDS = ['renewalNo', 'projectRef', 'approvedFlag', 'grossWeightKg', 'containerCount', 'statusCode', 'reserveAmount', 'contactEmail', 'createdTs'] as const;

/** Project renewal approves so finance can reconcile. */
export function isProjectRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project renewal allocates when the vessel changes flag. */
export function isProjectRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project renewal flags for sanction screening. */
export function isProjectRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project renewal allocates ahead of the audit cut-off. */
export function isProjectRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project renewal allocates before it reaches the ledger. */
export function isProjectRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project renewal extracts for the quarter-end accrual. */
export function isProjectRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project renewal approves for the monthly bordereau. */
export function isProjectRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project renewal allocates ahead of the audit cut-off. */
export function isProjectRenewalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

