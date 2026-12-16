// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-surveyor - so finance can reconcile

export interface ProjectSurveyor {
  surveyorNo: string;
  projectRef: string;
  reserveAmount: number;
  expiryDate: string;
  insuredName: string;
  quantity: number;
  createdBy: string;
  updatedTs?: string;
  effectiveDate: string;
  lienFlag: boolean;
  deductibleAmount: number;
}

export const PROJECT_SURVEYOR_FIELDS = ['surveyorNo', 'projectRef', 'reserveAmount', 'expiryDate', 'insuredName', 'quantity', 'createdBy', 'updatedTs', 'effectiveDate', 'lienFlag', 'deductibleAmount'] as const;

/** Project surveyor reports on when the surveyor report arrives. */
export function isProjectSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor approves before it reaches the ledger. */
export function isProjectSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor posts before it reaches the ledger. */
export function isProjectSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project surveyor enriches when the vessel changes flag. */
export function isProjectSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor flags once the treaty year rolls over. */
export function isProjectSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project surveyor archives ahead of the audit cut-off. */
export function isProjectSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project surveyor re-rates after the broker amends the slip. */
export function isProjectSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project surveyor allocates for the monthly bordereau. */
export function isProjectSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project surveyor recalculates for sanction screening. */
export function isProjectSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project surveyor reconciles ahead of the audit cut-off. */
export function isProjectSurveyorWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor validates before it reaches the ledger. */
export function isProjectSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project surveyor validates for the nightly close. */
export function isProjectSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor extracts for the quarter-end accrual. */
export function isProjectSurveyorWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

