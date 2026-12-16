// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-bordereau - for the claims handler queue

export interface ProjectBordereau {
  bordereauNo: string;
  projectRef: string;
  cancelledFlag: boolean;
  contactEmail: string;
  voyageRef: string;
  insuredName: string;
  brokerRef: string;
  remarks: string;
  deductibleAmount: number;
}

export const PROJECT_BORDEREAU_FIELDS = ['bordereauNo', 'projectRef', 'cancelledFlag', 'contactEmail', 'voyageRef', 'insuredName', 'brokerRef', 'remarks', 'deductibleAmount'] as const;

/** Project bordereau posts for sanction screening. */
export function isProjectBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project bordereau enriches so finance can reconcile. */
export function isProjectBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project bordereau posts for the nightly close. */
export function isProjectBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project bordereau allocates before it reaches the ledger. */
export function isProjectBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project bordereau extracts before it reaches the ledger. */
export function isProjectBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project bordereau recalculates for the quarter-end accrual. */
export function isProjectBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project bordereau reconciles when the surveyor report arrives. */
export function isProjectBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

