// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exposure - for the nightly close

export interface EmeaInlandExposure {
  exposureNo: string;
  inlandRef: string;
  lienFlag: boolean;
  netAmount: number;
  taxAmount: number;
  containerCount: number;
  statusCode: string;
  cargoClass: string;
  createdBy: string;
  grossWeightKg: number;
  quantity: number;
  deductibleAmount: number;
}

export const EMEA_INLAND_EXPOSURE_FIELDS = ['exposureNo', 'inlandRef', 'lienFlag', 'netAmount', 'taxAmount', 'containerCount', 'statusCode', 'cargoClass', 'createdBy', 'grossWeightKg', 'quantity', 'deductibleAmount'] as const;

/** Emea inland exposure archives for the nightly close. */
export function isEmeaInlandExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exposure archives when the surveyor report arrives. */
export function isEmeaInlandExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exposure flags for the nightly close. */
export function isEmeaInlandExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exposure allocates before it reaches the ledger. */
export function isEmeaInlandExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure extracts for the nightly close. */
export function isEmeaInlandExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exposure extracts for the quarter-end accrual. */
export function isEmeaInlandExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure allocates for the monthly bordereau. */
export function isEmeaInlandExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

