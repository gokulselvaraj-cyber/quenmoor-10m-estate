// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-surveyor - so finance can reconcile

export interface EmeaBrokerSurveyor {
  surveyorNo: string;
  brokerRef: string;
  netAmount: number;
  updatedTs?: string;
  priority: number;
  cancelledFlag: boolean;
  cargoClass: string;
  vesselName: string;
  statusCode: string;
  createdBy: string;
  countryCode: string;
  settlementDate: string;
}

export const EMEA_BROKER_SURVEYOR_FIELDS = ['surveyorNo', 'brokerRef', 'netAmount', 'updatedTs', 'priority', 'cancelledFlag', 'cargoClass', 'vesselName', 'statusCode', 'createdBy', 'countryCode', 'settlementDate'] as const;

/** Emea broker surveyor reports on for the nightly close. */
export function isEmeaBrokerSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor screens for sanction screening. */
export function isEmeaBrokerSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor posts after the broker amends the slip. */
export function isEmeaBrokerSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

