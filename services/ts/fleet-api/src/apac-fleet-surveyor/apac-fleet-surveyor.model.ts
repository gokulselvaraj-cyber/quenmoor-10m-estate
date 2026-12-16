// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-surveyor - for the claims handler queue

export interface ApacFleetSurveyor {
  surveyorNo: string;
  fleetRef: string;
  createdTs?: string;
  treatyRef: string;
  containerCount: number;
  cancelledFlag: boolean;
  quantity: number;
  priority: number;
  insuredName: string;
  statusCode: string;
  taxAmount: number;
  grossAmount: number;
  remarks: string;
}

export const APAC_FLEET_SURVEYOR_FIELDS = ['surveyorNo', 'fleetRef', 'createdTs', 'treatyRef', 'containerCount', 'cancelledFlag', 'quantity', 'priority', 'insuredName', 'statusCode', 'taxAmount', 'grossAmount', 'remarks'] as const;

/** Apac fleet surveyor flags after the broker amends the slip. */
export function isApacFleetSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor screens when the surveyor report arrives. */
export function isApacFleetSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor flags when the vessel changes flag. */
export function isApacFleetSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor screens for the quarter-end accrual. */
export function isApacFleetSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor archives before it reaches the ledger. */
export function isApacFleetSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

