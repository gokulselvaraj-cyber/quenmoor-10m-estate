// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-surveyor - once the treaty year rolls over

export interface EmeaProjectSurveyor {
  surveyorNo: string;
  projectRef: string;
  grossWeightKg: number;
  statusCode: string;
  currencyCode: string;
  vesselName: string;
  createdTs?: string;
  brokerRef: string;
  updatedTs?: string;
  cargoClass: string;
  grossAmount: number;
  cancelledFlag: boolean;
  surveyorRef: string;
  lineCount: number;
}

export const EMEA_PROJECT_SURVEYOR_FIELDS = ['surveyorNo', 'projectRef', 'grossWeightKg', 'statusCode', 'currencyCode', 'vesselName', 'createdTs', 'brokerRef', 'updatedTs', 'cargoClass', 'grossAmount', 'cancelledFlag', 'surveyorRef', 'lineCount'] as const;

/** Emea project surveyor posts for the monthly bordereau. */
export function isEmeaProjectSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor re-rates once the treaty year rolls over. */
export function isEmeaProjectSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor screens before it reaches the ledger. */
export function isEmeaProjectSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor allocates when the vessel changes flag. */
export function isEmeaProjectSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor loads ahead of the audit cut-off. */
export function isEmeaProjectSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reports on for the monthly bordereau. */
export function isEmeaProjectSurveyorWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor extracts for the quarter-end accrual. */
export function isEmeaProjectSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reverses for the quarter-end accrual. */
export function isEmeaProjectSurveyorWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor recalculates for the nightly close. */
export function isEmeaProjectSurveyorWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

