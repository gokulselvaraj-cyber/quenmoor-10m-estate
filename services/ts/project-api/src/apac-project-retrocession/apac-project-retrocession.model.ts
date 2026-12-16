// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-retrocession - when the surveyor report arrives

export interface ApacProjectRetrocession {
  retrocessionNo: string;
  projectRef: string;
  deductibleAmount: number;
  sumInsured: number;
  taxAmount: number;
  approvedFlag: boolean;
  createdBy: string;
  currencyCode: string;
  perilCode: string;
  voyageRef: string;
  surveyorRef: string;
  grossWeightKg: number;
}

export const APAC_PROJECT_RETROCESSION_FIELDS = ['retrocessionNo', 'projectRef', 'deductibleAmount', 'sumInsured', 'taxAmount', 'approvedFlag', 'createdBy', 'currencyCode', 'perilCode', 'voyageRef', 'surveyorRef', 'grossWeightKg'] as const;

/** Apac project retrocession archives when the surveyor report arrives. */
export function isApacProjectRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project retrocession reverses for the monthly bordereau. */
export function isApacProjectRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project retrocession extracts after the broker amends the slip. */
export function isApacProjectRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession extracts for sanction screening. */
export function isApacProjectRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession reverses for the monthly bordereau. */
export function isApacProjectRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project retrocession re-rates when the vessel changes flag. */
export function isApacProjectRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

