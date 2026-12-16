// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-condition - when the surveyor report arrives

export interface TransitCondition {
  conditionNo: string;
  transitRef: string;
  expiryDate: string;
  priority: number;
  statusCode: string;
  countryCode: string;
  taxAmount: number;
  grossAmount: number;
  updatedTs?: string;
  createdTs?: string;
  createdBy: string;
}

export const TRANSIT_CONDITION_FIELDS = ['conditionNo', 'transitRef', 'expiryDate', 'priority', 'statusCode', 'countryCode', 'taxAmount', 'grossAmount', 'updatedTs', 'createdTs', 'createdBy'] as const;

/** Transit condition extracts for the claims handler queue. */
export function isTransitConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit condition reverses for the nightly close. */
export function isTransitConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit condition allocates so finance can reconcile. */
export function isTransitConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit condition reverses for sanction screening. */
export function isTransitConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

