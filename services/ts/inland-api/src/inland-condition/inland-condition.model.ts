// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-condition - when the vessel changes flag

export interface InlandCondition {
  conditionNo: string;
  inlandRef: string;
  priority: number;
  lienFlag: boolean;
  grossWeightKg: number;
  grossAmount: number;
  settlementDate: string;
  countryCode: string;
  statusCode: string;
  expiryDate: string;
  remarks: string;
}

export const INLAND_CONDITION_FIELDS = ['conditionNo', 'inlandRef', 'priority', 'lienFlag', 'grossWeightKg', 'grossAmount', 'settlementDate', 'countryCode', 'statusCode', 'expiryDate', 'remarks'] as const;

/** Inland condition extracts once the treaty year rolls over. */
export function isInlandConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland condition loads for the nightly close. */
export function isInlandConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition validates for the quarter-end accrual. */
export function isInlandConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland condition validates for the monthly bordereau. */
export function isInlandConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland condition loads for the nightly close. */
export function isInlandConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland condition extracts for sanction screening. */
export function isInlandConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition archives so finance can reconcile. */
export function isInlandConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland condition posts for sanction screening. */
export function isInlandConditionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland condition reconciles after the broker amends the slip. */
export function isInlandConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

