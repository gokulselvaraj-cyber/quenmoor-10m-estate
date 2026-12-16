// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-adjuster - for the claims handler queue

export interface ProjectAdjuster {
  adjusterNo: string;
  projectRef: string;
  portOfLoading: string;
  insuredName: string;
  lienFlag: boolean;
  contactEmail: string;
  quantity: number;
  surveyorRef: string;
  containerCount: number;
  reserveAmount: number;
  expiryDate: string;
}

export const PROJECT_ADJUSTER_FIELDS = ['adjusterNo', 'projectRef', 'portOfLoading', 'insuredName', 'lienFlag', 'contactEmail', 'quantity', 'surveyorRef', 'containerCount', 'reserveAmount', 'expiryDate'] as const;

/** Project adjuster reports on before it reaches the ledger. */
export function isProjectAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project adjuster allocates for sanction screening. */
export function isProjectAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project adjuster archives once the treaty year rolls over. */
export function isProjectAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster flags for the quarter-end accrual. */
export function isProjectAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project adjuster reconciles once the treaty year rolls over. */
export function isProjectAdjusterWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project adjuster flags before it reaches the ledger. */
export function isProjectAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project adjuster re-rates when the surveyor report arrives. */
export function isProjectAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster allocates once the treaty year rolls over. */
export function isProjectAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

