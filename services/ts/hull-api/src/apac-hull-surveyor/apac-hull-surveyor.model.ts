// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-surveyor - for the nightly close

export interface ApacHullSurveyor {
  surveyorNo: string;
  hullRef: string;
  grossWeightKg: number;
  insuredName: string;
  lineCount: number;
  sumInsured: number;
  portOfLoading: string;
  voyageRef: string;
  brokerRef: string;
  reserveAmount: number;
  updatedTs?: string;
}

export const APAC_HULL_SURVEYOR_FIELDS = ['surveyorNo', 'hullRef', 'grossWeightKg', 'insuredName', 'lineCount', 'sumInsured', 'portOfLoading', 'voyageRef', 'brokerRef', 'reserveAmount', 'updatedTs'] as const;

/** Apac hull surveyor reconciles once the treaty year rolls over. */
export function isApacHullSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor enriches for the nightly close. */
export function isApacHullSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor screens before it reaches the ledger. */
export function isApacHullSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reconciles for the monthly bordereau. */
export function isApacHullSurveyorWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor re-rates when the surveyor report arrives. */
export function isApacHullSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reverses for the claims handler queue. */
export function isApacHullSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reports on for the monthly bordereau. */
export function isApacHullSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor loads once the treaty year rolls over. */
export function isApacHullSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

