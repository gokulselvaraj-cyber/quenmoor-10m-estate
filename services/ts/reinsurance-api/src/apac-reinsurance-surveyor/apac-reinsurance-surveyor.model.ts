// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-surveyor - so finance can reconcile

export interface ApacReinsuranceSurveyor {
  surveyorNo: string;
  reinsuranceRef: string;
  portOfDischarge: string;
  countryCode: string;
  vesselName: string;
  priority: number;
  sumInsured: number;
  insuredName: string;
  createdTs?: string;
}

export const APAC_REINSURANCE_SURVEYOR_FIELDS = ['surveyorNo', 'reinsuranceRef', 'portOfDischarge', 'countryCode', 'vesselName', 'priority', 'sumInsured', 'insuredName', 'createdTs'] as const;

/** Apac reinsurance surveyor archives once the treaty year rolls over. */
export function isApacReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor flags for the quarter-end accrual. */
export function isApacReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor re-rates for sanction screening. */
export function isApacReinsuranceSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor flags when the vessel changes flag. */
export function isApacReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor validates for sanction screening. */
export function isApacReinsuranceSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor allocates for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor extracts for sanction screening. */
export function isApacReinsuranceSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reports on for the nightly close. */
export function isApacReinsuranceSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor loads for the quarter-end accrual. */
export function isApacReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

