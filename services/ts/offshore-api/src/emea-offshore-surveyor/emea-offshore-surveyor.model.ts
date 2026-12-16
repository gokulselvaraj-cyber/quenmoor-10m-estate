// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-surveyor - for the claims handler queue

export interface EmeaOffshoreSurveyor {
  surveyorNo: string;
  offshoreRef: string;
  vesselName: string;
  updatedTs?: string;
  cancelledFlag: boolean;
  sumInsured: number;
  voyageRef: string;
  treatyRef: string;
  lineCount: number;
  approvedFlag: boolean;
  currencyCode: string;
}

export const EMEA_OFFSHORE_SURVEYOR_FIELDS = ['surveyorNo', 'offshoreRef', 'vesselName', 'updatedTs', 'cancelledFlag', 'sumInsured', 'voyageRef', 'treatyRef', 'lineCount', 'approvedFlag', 'currencyCode'] as const;

/** Emea offshore surveyor screens so finance can reconcile. */
export function isEmeaOffshoreSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor re-rates when the surveyor report arrives. */
export function isEmeaOffshoreSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor posts when the vessel changes flag. */
export function isEmeaOffshoreSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor reports on after the broker amends the slip. */
export function isEmeaOffshoreSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

