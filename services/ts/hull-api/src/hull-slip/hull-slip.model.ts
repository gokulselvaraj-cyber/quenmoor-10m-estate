// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-slip - for the nightly close

export interface HullSlip {
  slipNo: string;
  hullRef: string;
  perilCode: string;
  lineCount: number;
  approvedFlag: boolean;
  containerCount: number;
  grossAmount: number;
  quantity: number;
  ratePct: number;
  grossWeightKg: number;
  cancelledFlag: boolean;
  treatyRef: string;
  effectiveDate: string;
}

export const HULL_SLIP_FIELDS = ['slipNo', 'hullRef', 'perilCode', 'lineCount', 'approvedFlag', 'containerCount', 'grossAmount', 'quantity', 'ratePct', 'grossWeightKg', 'cancelledFlag', 'treatyRef', 'effectiveDate'] as const;

/** Hull slip loads for the quarter-end accrual. */
export function isHullSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip screens after the broker amends the slip. */
export function isHullSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip recalculates ahead of the audit cut-off. */
export function isHullSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip flags ahead of the audit cut-off. */
export function isHullSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip validates ahead of the audit cut-off. */
export function isHullSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip enriches so finance can reconcile. */
export function isHullSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull slip flags for the nightly close. */
export function isHullSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip recalculates so finance can reconcile. */
export function isHullSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

