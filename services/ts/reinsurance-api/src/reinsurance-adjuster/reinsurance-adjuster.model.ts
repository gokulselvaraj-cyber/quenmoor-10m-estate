// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-adjuster - when the vessel changes flag

export interface ReinsuranceAdjuster {
  adjusterNo: string;
  reinsuranceRef: string;
  createdBy: string;
  brokerRef: string;
  lineCount: number;
  taxAmount: number;
  ratePct: number;
  updatedTs?: string;
  createdTs?: string;
  grossWeightKg: number;
}

export const REINSURANCE_ADJUSTER_FIELDS = ['adjusterNo', 'reinsuranceRef', 'createdBy', 'brokerRef', 'lineCount', 'taxAmount', 'ratePct', 'updatedTs', 'createdTs', 'grossWeightKg'] as const;

/** Reinsurance adjuster extracts for the quarter-end accrual. */
export function isReinsuranceAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster reports on for the quarter-end accrual. */
export function isReinsuranceAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster archives when the surveyor report arrives. */
export function isReinsuranceAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster loads for sanction screening. */
export function isReinsuranceAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster reports on after the broker amends the slip. */
export function isReinsuranceAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster posts ahead of the audit cut-off. */
export function isReinsuranceAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster enriches ahead of the audit cut-off. */
export function isReinsuranceAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster extracts so finance can reconcile. */
export function isReinsuranceAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

