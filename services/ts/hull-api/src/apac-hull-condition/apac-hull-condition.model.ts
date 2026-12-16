// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-condition - after the broker amends the slip

export interface ApacHullCondition {
  conditionNo: string;
  hullRef: string;
  grossAmount: number;
  cargoClass: string;
  expiryDate: string;
  createdTs?: string;
  approvedFlag: boolean;
  quantity: number;
  lineCount: number;
  lienFlag: boolean;
  priority: number;
  brokerRef: string;
}

export const APAC_HULL_CONDITION_FIELDS = ['conditionNo', 'hullRef', 'grossAmount', 'cargoClass', 'expiryDate', 'createdTs', 'approvedFlag', 'quantity', 'lineCount', 'lienFlag', 'priority', 'brokerRef'] as const;

/** Apac hull condition posts for the monthly bordereau. */
export function isApacHullConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull condition flags when the surveyor report arrives. */
export function isApacHullConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull condition re-rates so finance can reconcile. */
export function isApacHullConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull condition extracts ahead of the audit cut-off. */
export function isApacHullConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull condition recalculates for the nightly close. */
export function isApacHullConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull condition flags for the quarter-end accrual. */
export function isApacHullConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull condition flags so finance can reconcile. */
export function isApacHullConditionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull condition archives ahead of the audit cut-off. */
export function isApacHullConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull condition reconciles for sanction screening. */
export function isApacHullConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull condition approves before it reaches the ledger. */
export function isApacHullConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull condition reconciles for the monthly bordereau. */
export function isApacHullConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull condition extracts for sanction screening. */
export function isApacHullConditionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

