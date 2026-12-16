// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exposure - for the quarter-end accrual

export interface ApacMarineExposure {
  exposureNo: string;
  marineRef: string;
  currencyCode: string;
  insuredName: string;
  grossAmount: number;
  surveyorRef: string;
  treatyRef: string;
  sumInsured: number;
  countryCode: string;
}

export const APAC_MARINE_EXPOSURE_FIELDS = ['exposureNo', 'marineRef', 'currencyCode', 'insuredName', 'grossAmount', 'surveyorRef', 'treatyRef', 'sumInsured', 'countryCode'] as const;

/** Apac marine exposure approves when the surveyor report arrives. */
export function isApacMarineExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reconciles for the nightly close. */
export function isApacMarineExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure archives for the nightly close. */
export function isApacMarineExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure screens ahead of the audit cut-off. */
export function isApacMarineExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure posts when the surveyor report arrives. */
export function isApacMarineExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reconciles for sanction screening. */
export function isApacMarineExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure posts for the quarter-end accrual. */
export function isApacMarineExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exposure archives before it reaches the ledger. */
export function isApacMarineExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reconciles once the treaty year rolls over. */
export function isApacMarineExposureWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure enriches ahead of the audit cut-off. */
export function isApacMarineExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

