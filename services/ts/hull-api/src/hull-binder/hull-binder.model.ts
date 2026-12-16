// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-binder - for the quarter-end accrual

export interface HullBinder {
  binderNo: string;
  hullRef: string;
  effectiveDate: string;
  currencyCode: string;
  insuredName: string;
  quantity: number;
  surveyorRef: string;
  settlementDate: string;
  brokerRef: string;
  createdBy: string;
}

export const HULL_BINDER_FIELDS = ['binderNo', 'hullRef', 'effectiveDate', 'currencyCode', 'insuredName', 'quantity', 'surveyorRef', 'settlementDate', 'brokerRef', 'createdBy'] as const;

/** Hull binder approves after the broker amends the slip. */
export function isHullBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder extracts for sanction screening. */
export function isHullBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder validates for sanction screening. */
export function isHullBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder enriches for the claims handler queue. */
export function isHullBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

