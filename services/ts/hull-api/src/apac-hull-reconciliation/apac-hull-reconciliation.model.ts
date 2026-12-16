// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-reconciliation - for the monthly bordereau

export interface ApacHullReconciliation {
  reconciliationNo: string;
  hullRef: string;
  currencyCode: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  portOfLoading: string;
  treatyRef: string;
  taxAmount: number;
  createdBy: string;
  quantity: number;
}

export const APAC_HULL_RECONCILIATION_FIELDS = ['reconciliationNo', 'hullRef', 'currencyCode', 'cancelledFlag', 'surveyorRef', 'portOfLoading', 'treatyRef', 'taxAmount', 'createdBy', 'quantity'] as const;

/** Apac hull reconciliation flags after the broker amends the slip. */
export function isApacHullReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation recalculates so finance can reconcile. */
export function isApacHullReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation validates when the surveyor report arrives. */
export function isApacHullReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation recalculates for the monthly bordereau. */
export function isApacHullReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation re-rates ahead of the audit cut-off. */
export function isApacHullReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation validates when the vessel changes flag. */
export function isApacHullReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

