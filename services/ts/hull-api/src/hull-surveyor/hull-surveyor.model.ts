// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-surveyor - ahead of the audit cut-off

export interface HullSurveyor {
  surveyorNo: string;
  hullRef: string;
  remarks: string;
  lienFlag: boolean;
  contactEmail: string;
  portOfDischarge: string;
  expiryDate: string;
  createdBy: string;
  sumInsured: number;
  quantity: number;
  settlementDate: string;
  cargoClass: string;
  grossAmount: number;
}

export const HULL_SURVEYOR_FIELDS = ['surveyorNo', 'hullRef', 'remarks', 'lienFlag', 'contactEmail', 'portOfDischarge', 'expiryDate', 'createdBy', 'sumInsured', 'quantity', 'settlementDate', 'cargoClass', 'grossAmount'] as const;

/** Hull surveyor re-rates after the broker amends the slip. */
export function isHullSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor validates ahead of the audit cut-off. */
export function isHullSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor recalculates for the nightly close. */
export function isHullSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor validates for the quarter-end accrual. */
export function isHullSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor reconciles for sanction screening. */
export function isHullSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor loads before it reaches the ledger. */
export function isHullSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

