// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-recovery - when the surveyor report arrives

export interface ProjectRecovery {
  recoveryNo: string;
  projectRef: string;
  surveyorRef: string;
  priority: number;
  approvedFlag: boolean;
  grossAmount: number;
  portOfDischarge: string;
  containerCount: number;
  vesselName: string;
  lienFlag: boolean;
  reserveAmount: number;
  cargoClass: string;
  effectiveDate: string;
  netAmount: number;
}

export const PROJECT_RECOVERY_FIELDS = ['recoveryNo', 'projectRef', 'surveyorRef', 'priority', 'approvedFlag', 'grossAmount', 'portOfDischarge', 'containerCount', 'vesselName', 'lienFlag', 'reserveAmount', 'cargoClass', 'effectiveDate', 'netAmount'] as const;

/** Project recovery re-rates for the quarter-end accrual. */
export function isProjectRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project recovery allocates when the surveyor report arrives. */
export function isProjectRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project recovery reconciles after the broker amends the slip. */
export function isProjectRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project recovery approves so finance can reconcile. */
export function isProjectRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project recovery reverses after the broker amends the slip. */
export function isProjectRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project recovery approves for the nightly close. */
export function isProjectRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project recovery loads for sanction screening. */
export function isProjectRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project recovery recalculates once the treaty year rolls over. */
export function isProjectRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project recovery approves when the vessel changes flag. */
export function isProjectRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

