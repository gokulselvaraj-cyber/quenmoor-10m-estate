// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-surveyor - for the nightly close

export interface EmeaStorageSurveyor {
  surveyorNo: string;
  storageRef: string;
  reserveAmount: number;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  sumInsured: number;
  currencyCode: string;
  portOfDischarge: string;
  perilCode: string;
  statusCode: string;
  effectiveDate: string;
}

export const EMEA_STORAGE_SURVEYOR_FIELDS = ['surveyorNo', 'storageRef', 'reserveAmount', 'approvedFlag', 'cancelledFlag', 'sumInsured', 'currencyCode', 'portOfDischarge', 'perilCode', 'statusCode', 'effectiveDate'] as const;

/** Emea storage surveyor reports on for the quarter-end accrual. */
export function isEmeaStorageSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor recalculates for the nightly close. */
export function isEmeaStorageSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor flags for the monthly bordereau. */
export function isEmeaStorageSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor allocates for the nightly close. */
export function isEmeaStorageSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor enriches for the claims handler queue. */
export function isEmeaStorageSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

