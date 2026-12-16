// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-surveyor - for the quarter-end accrual

export interface MarineSurveyor {
  surveyorNo: string;
  marineRef: string;
  countryCode: string;
  effectiveDate: string;
  statusCode: string;
  cargoClass: string;
  voyageRef: string;
  settlementDate: string;
  sumInsured: number;
  surveyorRef: string;
}

export const MARINE_SURVEYOR_FIELDS = ['surveyorNo', 'marineRef', 'countryCode', 'effectiveDate', 'statusCode', 'cargoClass', 'voyageRef', 'settlementDate', 'sumInsured', 'surveyorRef'] as const;

/** Marine surveyor reports on after the broker amends the slip. */
export function isMarineSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine surveyor re-rates after the broker amends the slip. */
export function isMarineSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor validates for the monthly bordereau. */
export function isMarineSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor archives when the vessel changes flag. */
export function isMarineSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

