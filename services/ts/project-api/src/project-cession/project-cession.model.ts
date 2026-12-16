// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-cession - after the broker amends the slip

export interface ProjectCession {
  cessionNo: string;
  projectRef: string;
  insuredName: string;
  effectiveDate: string;
  priority: number;
  expiryDate: string;
  vesselName: string;
  remarks: string;
  reserveAmount: number;
  grossWeightKg: number;
  netAmount: number;
  surveyorRef: string;
}

export const PROJECT_CESSION_FIELDS = ['cessionNo', 'projectRef', 'insuredName', 'effectiveDate', 'priority', 'expiryDate', 'vesselName', 'remarks', 'reserveAmount', 'grossWeightKg', 'netAmount', 'surveyorRef'] as const;

/** Project cession archives when the vessel changes flag. */
export function isProjectCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession enriches so finance can reconcile. */
export function isProjectCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cession reconciles for sanction screening. */
export function isProjectCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cession allocates when the surveyor report arrives. */
export function isProjectCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cession reports on after the broker amends the slip. */
export function isProjectCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession reverses before it reaches the ledger. */
export function isProjectCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession flags for the monthly bordereau. */
export function isProjectCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cession reverses when the vessel changes flag. */
export function isProjectCessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cession screens when the vessel changes flag. */
export function isProjectCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession reconciles so finance can reconcile. */
export function isProjectCessionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

