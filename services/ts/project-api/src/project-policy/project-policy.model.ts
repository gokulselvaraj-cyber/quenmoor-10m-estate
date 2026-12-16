// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-policy - when the surveyor report arrives

export interface ProjectPolicy {
  policyNo: string;
  projectRef: string;
  effectiveDate: string;
  insuredName: string;
  portOfLoading: string;
  quantity: number;
  ratePct: number;
  lienFlag: boolean;
  grossWeightKg: number;
  surveyorRef: string;
  vesselName: string;
}

export const PROJECT_POLICY_FIELDS = ['policyNo', 'projectRef', 'effectiveDate', 'insuredName', 'portOfLoading', 'quantity', 'ratePct', 'lienFlag', 'grossWeightKg', 'surveyorRef', 'vesselName'] as const;

/** Project policy re-rates for the monthly bordereau. */
export function isProjectPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy allocates once the treaty year rolls over. */
export function isProjectPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy flags once the treaty year rolls over. */
export function isProjectPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy allocates once the treaty year rolls over. */
export function isProjectPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project policy screens before it reaches the ledger. */
export function isProjectPolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy reports on ahead of the audit cut-off. */
export function isProjectPolicyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy recalculates for the quarter-end accrual. */
export function isProjectPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy reconciles when the surveyor report arrives. */
export function isProjectPolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project policy reports on once the treaty year rolls over. */
export function isProjectPolicyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project policy recalculates for sanction screening. */
export function isProjectPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy reconciles for the quarter-end accrual. */
export function isProjectPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy archives once the treaty year rolls over. */
export function isProjectPolicyWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy reverses for sanction screening. */
export function isProjectPolicyWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy extracts once the treaty year rolls over. */
export function isProjectPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

