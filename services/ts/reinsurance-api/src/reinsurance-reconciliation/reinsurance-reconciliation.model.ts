// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reconciliation - for the monthly bordereau

export interface ReinsuranceReconciliation {
  reconciliationNo: string;
  reinsuranceRef: string;
  insuredName: string;
  grossAmount: number;
  updatedTs?: string;
  reserveAmount: number;
  ratePct: number;
  statusCode: string;
  currencyCode: string;
  perilCode: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  lineCount: number;
}

export const REINSURANCE_RECONCILIATION_FIELDS = ['reconciliationNo', 'reinsuranceRef', 'insuredName', 'grossAmount', 'updatedTs', 'reserveAmount', 'ratePct', 'statusCode', 'currencyCode', 'perilCode', 'cancelledFlag', 'lienFlag', 'lineCount'] as const;

/** Reinsurance reconciliation re-rates for the quarter-end accrual. */
export function isReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reports on for sanction screening. */
export function isReinsuranceReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation archives after the broker amends the slip. */
export function isReinsuranceReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reconciles for the nightly close. */
export function isReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation screens ahead of the audit cut-off. */
export function isReinsuranceReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reconciles once the treaty year rolls over. */
export function isReinsuranceReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation re-rates for the quarter-end accrual. */
export function isReinsuranceReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reconciles once the treaty year rolls over. */
export function isReinsuranceReconciliationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation screens when the vessel changes flag. */
export function isReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

