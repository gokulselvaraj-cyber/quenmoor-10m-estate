// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-hold - ahead of the audit cut-off

export interface HullHold {
  holdNo: string;
  hullRef: string;
  contactEmail: string;
  settlementDate: string;
  remarks: string;
  surveyorRef: string;
  priority: number;
  lineCount: number;
  createdBy: string;
  effectiveDate: string;
  approvedFlag: boolean;
  statusCode: string;
  perilCode: string;
}

export const HULL_HOLD_FIELDS = ['holdNo', 'hullRef', 'contactEmail', 'settlementDate', 'remarks', 'surveyorRef', 'priority', 'lineCount', 'createdBy', 'effectiveDate', 'approvedFlag', 'statusCode', 'perilCode'] as const;

/** Hull hold re-rates for sanction screening. */
export function isHullHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull hold approves so finance can reconcile. */
export function isHullHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull hold enriches after the broker amends the slip. */
export function isHullHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull hold reverses for the nightly close. */
export function isHullHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

