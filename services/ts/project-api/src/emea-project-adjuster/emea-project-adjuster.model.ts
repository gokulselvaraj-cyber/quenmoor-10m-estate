// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-adjuster - once the treaty year rolls over

export interface EmeaProjectAdjuster {
  adjusterNo: string;
  projectRef: string;
  grossWeightKg: number;
  voyageRef: string;
  updatedTs?: string;
  contactEmail: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  remarks: string;
  ratePct: number;
  countryCode: string;
  expiryDate: string;
  surveyorRef: string;
  createdTs?: string;
}

export const EMEA_PROJECT_ADJUSTER_FIELDS = ['adjusterNo', 'projectRef', 'grossWeightKg', 'voyageRef', 'updatedTs', 'contactEmail', 'approvedFlag', 'cancelledFlag', 'remarks', 'ratePct', 'countryCode', 'expiryDate', 'surveyorRef', 'createdTs'] as const;

/** Emea project adjuster validates for sanction screening. */
export function isEmeaProjectAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster allocates after the broker amends the slip. */
export function isEmeaProjectAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster reconciles once the treaty year rolls over. */
export function isEmeaProjectAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster loads after the broker amends the slip. */
export function isEmeaProjectAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster flags for the nightly close. */
export function isEmeaProjectAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster reconciles before it reaches the ledger. */
export function isEmeaProjectAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster loads when the surveyor report arrives. */
export function isEmeaProjectAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster posts before it reaches the ledger. */
export function isEmeaProjectAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

