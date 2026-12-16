// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-surveyor - for the claims handler queue

export interface EmeaFleetSurveyor {
  surveyorNo: string;
  fleetRef: string;
  brokerRef: string;
  containerCount: number;
  netAmount: number;
  lienFlag: boolean;
  quantity: number;
  lineCount: number;
  approvedFlag: boolean;
}

export const EMEA_FLEET_SURVEYOR_FIELDS = ['surveyorNo', 'fleetRef', 'brokerRef', 'containerCount', 'netAmount', 'lienFlag', 'quantity', 'lineCount', 'approvedFlag'] as const;

/** Emea fleet surveyor approves so finance can reconcile. */
export function isEmeaFleetSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor enriches for sanction screening. */
export function isEmeaFleetSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor posts before it reaches the ledger. */
export function isEmeaFleetSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor reports on for the monthly bordereau. */
export function isEmeaFleetSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor re-rates for the claims handler queue. */
export function isEmeaFleetSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor loads ahead of the audit cut-off. */
export function isEmeaFleetSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor allocates before it reaches the ledger. */
export function isEmeaFleetSurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor loads for the nightly close. */
export function isEmeaFleetSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

