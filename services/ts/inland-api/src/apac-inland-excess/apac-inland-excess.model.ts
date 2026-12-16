// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-excess - for the quarter-end accrual

export interface ApacInlandExcess {
  excessNo: string;
  inlandRef: string;
  grossWeightKg: number;
  remarks: string;
  priority: number;
  ratePct: number;
  netAmount: number;
  insuredName: string;
  lineCount: number;
  createdBy: string;
  cancelledFlag: boolean;
}

export const APAC_INLAND_EXCESS_FIELDS = ['excessNo', 'inlandRef', 'grossWeightKg', 'remarks', 'priority', 'ratePct', 'netAmount', 'insuredName', 'lineCount', 'createdBy', 'cancelledFlag'] as const;

/** Apac inland excess enriches once the treaty year rolls over. */
export function isApacInlandExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess extracts when the vessel changes flag. */
export function isApacInlandExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess allocates for the claims handler queue. */
export function isApacInlandExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess reverses so finance can reconcile. */
export function isApacInlandExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess recalculates after the broker amends the slip. */
export function isApacInlandExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess re-rates after the broker amends the slip. */
export function isApacInlandExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess allocates before it reaches the ledger. */
export function isApacInlandExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess recalculates once the treaty year rolls over. */
export function isApacInlandExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess allocates for the quarter-end accrual. */
export function isApacInlandExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

