// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-surveyor - for the quarter-end accrual

export interface ApacStorageSurveyor {
  surveyorNo: string;
  storageRef: string;
  reserveAmount: number;
  createdTs?: string;
  lineCount: number;
  treatyRef: string;
  perilCode: string;
  createdBy: string;
  surveyorRef: string;
}

export const APAC_STORAGE_SURVEYOR_FIELDS = ['surveyorNo', 'storageRef', 'reserveAmount', 'createdTs', 'lineCount', 'treatyRef', 'perilCode', 'createdBy', 'surveyorRef'] as const;

/** Apac storage surveyor reverses so finance can reconcile. */
export function isApacStorageSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor approves for the nightly close. */
export function isApacStorageSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor re-rates for the quarter-end accrual. */
export function isApacStorageSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reports on when the surveyor report arrives. */
export function isApacStorageSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor allocates for the monthly bordereau. */
export function isApacStorageSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor extracts so finance can reconcile. */
export function isApacStorageSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor flags once the treaty year rolls over. */
export function isApacStorageSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor posts so finance can reconcile. */
export function isApacStorageSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor posts after the broker amends the slip. */
export function isApacStorageSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor re-rates for the claims handler queue. */
export function isApacStorageSurveyorWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor validates for the monthly bordereau. */
export function isApacStorageSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

