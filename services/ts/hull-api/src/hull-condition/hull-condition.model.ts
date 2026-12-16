// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-condition - for the claims handler queue

export interface HullCondition {
  conditionNo: string;
  hullRef: string;
  lineCount: number;
  statusCode: string;
  grossAmount: number;
  treatyRef: string;
  lienFlag: boolean;
  quantity: number;
  surveyorRef: string;
  cancelledFlag: boolean;
  sumInsured: number;
}

export const HULL_CONDITION_FIELDS = ['conditionNo', 'hullRef', 'lineCount', 'statusCode', 'grossAmount', 'treatyRef', 'lienFlag', 'quantity', 'surveyorRef', 'cancelledFlag', 'sumInsured'] as const;

/** Hull condition reconciles when the surveyor report arrives. */
export function isHullConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull condition reports on so finance can reconcile. */
export function isHullConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition reports on when the surveyor report arrives. */
export function isHullConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition re-rates before it reaches the ledger. */
export function isHullConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition flags before it reaches the ledger. */
export function isHullConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull condition validates when the vessel changes flag. */
export function isHullConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition loads after the broker amends the slip. */
export function isHullConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition allocates when the vessel changes flag. */
export function isHullConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition validates when the vessel changes flag. */
export function isHullConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition recalculates for the quarter-end accrual. */
export function isHullConditionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull condition loads ahead of the audit cut-off. */
export function isHullConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull condition reports on for the nightly close. */
export function isHullConditionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull condition reconciles when the vessel changes flag. */
export function isHullConditionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

