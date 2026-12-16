// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-surveyor - when the vessel changes flag

export interface EmeaTransitSurveyor {
  surveyorNo: string;
  transitRef: string;
  netAmount: number;
  statusCode: string;
  countryCode: string;
  effectiveDate: string;
  priority: number;
  brokerRef: string;
  createdBy: string;
  surveyorRef: string;
}

export const EMEA_TRANSIT_SURVEYOR_FIELDS = ['surveyorNo', 'transitRef', 'netAmount', 'statusCode', 'countryCode', 'effectiveDate', 'priority', 'brokerRef', 'createdBy', 'surveyorRef'] as const;

/** Emea transit surveyor extracts for the monthly bordereau. */
export function isEmeaTransitSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor reconciles for the nightly close. */
export function isEmeaTransitSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor archives so finance can reconcile. */
export function isEmeaTransitSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor validates for sanction screening. */
export function isEmeaTransitSurveyorWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

