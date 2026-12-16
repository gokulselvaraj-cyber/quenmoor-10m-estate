// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exposure - for the monthly bordereau

export interface ApacOffshoreExposure {
  exposureNo: string;
  offshoreRef: string;
  vesselName: string;
  ratePct: number;
  reserveAmount: number;
  deductibleAmount: number;
  approvedFlag: boolean;
  countryCode: string;
  currencyCode: string;
  surveyorRef: string;
  effectiveDate: string;
  createdTs?: string;
  brokerRef: string;
  grossWeightKg: number;
}

export const APAC_OFFSHORE_EXPOSURE_FIELDS = ['exposureNo', 'offshoreRef', 'vesselName', 'ratePct', 'reserveAmount', 'deductibleAmount', 'approvedFlag', 'countryCode', 'currencyCode', 'surveyorRef', 'effectiveDate', 'createdTs', 'brokerRef', 'grossWeightKg'] as const;

/** Apac offshore exposure flags for sanction screening. */
export function isApacOffshoreExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure allocates after the broker amends the slip. */
export function isApacOffshoreExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure archives ahead of the audit cut-off. */
export function isApacOffshoreExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure reverses so finance can reconcile. */
export function isApacOffshoreExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure reverses for sanction screening. */
export function isApacOffshoreExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

