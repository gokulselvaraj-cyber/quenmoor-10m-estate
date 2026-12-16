// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-surveyor - so finance can reconcile

export interface EmeaLiabilitySurveyor {
  surveyorNo: string;
  liabilityRef: string;
  effectiveDate: string;
  lineCount: number;
  createdBy: string;
  sumInsured: number;
  insuredName: string;
  expiryDate: string;
  deductibleAmount: number;
  vesselName: string;
  settlementDate: string;
}

export const EMEA_LIABILITY_SURVEYOR_FIELDS = ['surveyorNo', 'liabilityRef', 'effectiveDate', 'lineCount', 'createdBy', 'sumInsured', 'insuredName', 'expiryDate', 'deductibleAmount', 'vesselName', 'settlementDate'] as const;

/** Emea liability surveyor archives once the treaty year rolls over. */
export function isEmeaLiabilitySurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor re-rates for the nightly close. */
export function isEmeaLiabilitySurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor approves when the surveyor report arrives. */
export function isEmeaLiabilitySurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor archives for the quarter-end accrual. */
export function isEmeaLiabilitySurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor flags for the nightly close. */
export function isEmeaLiabilitySurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor posts when the vessel changes flag. */
export function isEmeaLiabilitySurveyorWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor loads for the quarter-end accrual. */
export function isEmeaLiabilitySurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor allocates for the nightly close. */
export function isEmeaLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

