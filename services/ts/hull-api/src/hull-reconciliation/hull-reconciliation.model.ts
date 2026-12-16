// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-reconciliation - ahead of the audit cut-off

export interface HullReconciliation {
  reconciliationNo: string;
  hullRef: string;
  contactEmail: string;
  quantity: number;
  perilCode: string;
  lienFlag: boolean;
  taxAmount: number;
  statusCode: string;
  insuredName: string;
}

export const HULL_RECONCILIATION_FIELDS = ['reconciliationNo', 'hullRef', 'contactEmail', 'quantity', 'perilCode', 'lienFlag', 'taxAmount', 'statusCode', 'insuredName'] as const;

/** Hull reconciliation screens for sanction screening. */
export function isHullReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation enriches once the treaty year rolls over. */
export function isHullReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation posts after the broker amends the slip. */
export function isHullReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation re-rates so finance can reconcile. */
export function isHullReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reverses ahead of the audit cut-off. */
export function isHullReconciliationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

