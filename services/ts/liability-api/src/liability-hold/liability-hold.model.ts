// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-hold - for the claims handler queue

export interface LiabilityHold {
  holdNo: string;
  liabilityRef: string;
  lienFlag: boolean;
  priority: number;
  updatedTs?: string;
  surveyorRef: string;
  portOfLoading: string;
  statusCode: string;
  vesselName: string;
}

export const LIABILITY_HOLD_FIELDS = ['holdNo', 'liabilityRef', 'lienFlag', 'priority', 'updatedTs', 'surveyorRef', 'portOfLoading', 'statusCode', 'vesselName'] as const;

/** Liability hold flags when the surveyor report arrives. */
export function isLiabilityHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold reverses so finance can reconcile. */
export function isLiabilityHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold reconciles for the quarter-end accrual. */
export function isLiabilityHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold screens for sanction screening. */
export function isLiabilityHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

