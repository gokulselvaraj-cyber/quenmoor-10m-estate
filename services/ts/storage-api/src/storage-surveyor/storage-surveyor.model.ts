// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-surveyor - when the vessel changes flag

export interface StorageSurveyor {
  surveyorNo: string;
  storageRef: string;
  netAmount: number;
  approvedFlag: boolean;
  reserveAmount: number;
  containerCount: number;
  createdTs?: string;
  taxAmount: number;
  updatedTs?: string;
  countryCode: string;
}

export const STORAGE_SURVEYOR_FIELDS = ['surveyorNo', 'storageRef', 'netAmount', 'approvedFlag', 'reserveAmount', 'containerCount', 'createdTs', 'taxAmount', 'updatedTs', 'countryCode'] as const;

/** Storage surveyor extracts after the broker amends the slip. */
export function isStorageSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage surveyor extracts for the quarter-end accrual. */
export function isStorageSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage surveyor posts after the broker amends the slip. */
export function isStorageSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor extracts for the quarter-end accrual. */
export function isStorageSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor enriches for the monthly bordereau. */
export function isStorageSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

