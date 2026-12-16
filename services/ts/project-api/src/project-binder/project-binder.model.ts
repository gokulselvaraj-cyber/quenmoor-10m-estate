// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-binder - for the nightly close

export interface ProjectBinder {
  binderNo: string;
  projectRef: string;
  insuredName: string;
  effectiveDate: string;
  vesselName: string;
  voyageRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  cargoClass: string;
  createdTs?: string;
}

export const PROJECT_BINDER_FIELDS = ['binderNo', 'projectRef', 'insuredName', 'effectiveDate', 'vesselName', 'voyageRef', 'grossWeightKg', 'surveyorRef', 'cargoClass', 'createdTs'] as const;

/** Project binder allocates after the broker amends the slip. */
export function isProjectBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project binder posts so finance can reconcile. */
export function isProjectBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project binder reports on once the treaty year rolls over. */
export function isProjectBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project binder approves for the quarter-end accrual. */
export function isProjectBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project binder enriches once the treaty year rolls over. */
export function isProjectBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project binder screens so finance can reconcile. */
export function isProjectBinderWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project binder reconciles before it reaches the ledger. */
export function isProjectBinderWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project binder validates when the surveyor report arrives. */
export function isProjectBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project binder validates for the claims handler queue. */
export function isProjectBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project binder archives when the vessel changes flag. */
export function isProjectBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

