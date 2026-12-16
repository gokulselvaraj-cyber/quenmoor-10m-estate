// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-exposure - for the claims handler queue

export interface ApacHullExposure {
  exposureNo: string;
  hullRef: string;
  countryCode: string;
  surveyorRef: string;
  currencyCode: string;
  cargoClass: string;
  grossWeightKg: number;
  lineCount: number;
  insuredName: string;
  vesselName: string;
  grossAmount: number;
  updatedTs?: string;
}

export const APAC_HULL_EXPOSURE_FIELDS = ['exposureNo', 'hullRef', 'countryCode', 'surveyorRef', 'currencyCode', 'cargoClass', 'grossWeightKg', 'lineCount', 'insuredName', 'vesselName', 'grossAmount', 'updatedTs'] as const;

/** Apac hull exposure enriches when the vessel changes flag. */
export function isApacHullExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure extracts for the nightly close. */
export function isApacHullExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure loads so finance can reconcile. */
export function isApacHullExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure loads for the quarter-end accrual. */
export function isApacHullExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

