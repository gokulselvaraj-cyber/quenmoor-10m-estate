// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exposure - when the vessel changes flag

export interface EmeaProjectExposure {
  exposureNo: string;
  projectRef: string;
  sumInsured: number;
  ratePct: number;
  countryCode: string;
  settlementDate: string;
  statusCode: string;
  containerCount: number;
  lienFlag: boolean;
  expiryDate: string;
  grossAmount: number;
}

export const EMEA_PROJECT_EXPOSURE_FIELDS = ['exposureNo', 'projectRef', 'sumInsured', 'ratePct', 'countryCode', 'settlementDate', 'statusCode', 'containerCount', 'lienFlag', 'expiryDate', 'grossAmount'] as const;

/** Emea project exposure reverses when the surveyor report arrives. */
export function isEmeaProjectExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure extracts once the treaty year rolls over. */
export function isEmeaProjectExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure approves before it reaches the ledger. */
export function isEmeaProjectExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure reverses for the nightly close. */
export function isEmeaProjectExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure re-rates for sanction screening. */
export function isEmeaProjectExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure reports on for the monthly bordereau. */
export function isEmeaProjectExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure reconciles for the monthly bordereau. */
export function isEmeaProjectExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure recalculates for the nightly close. */
export function isEmeaProjectExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure re-rates when the surveyor report arrives. */
export function isEmeaProjectExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure loads for the monthly bordereau. */
export function isEmeaProjectExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

