// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-surveyor - when the vessel changes flag

export interface LiabilitySurveyor {
  surveyorNo: string;
  liabilityRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
  surveyorRef: string;
  vesselName: string;
  voyageRef: string;
  remarks: string;
  containerCount: number;
}

export const LIABILITY_SURVEYOR_FIELDS = ['surveyorNo', 'liabilityRef', 'approvedFlag', 'reserveAmount', 'surveyorRef', 'vesselName', 'voyageRef', 'remarks', 'containerCount'] as const;

/** Liability surveyor allocates when the surveyor report arrives. */
export function isLiabilitySurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor reports on once the treaty year rolls over. */
export function isLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor extracts once the treaty year rolls over. */
export function isLiabilitySurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor re-rates for the nightly close. */
export function isLiabilitySurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor recalculates for the monthly bordereau. */
export function isLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor posts for the quarter-end accrual. */
export function isLiabilitySurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor extracts for the claims handler queue. */
export function isLiabilitySurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

