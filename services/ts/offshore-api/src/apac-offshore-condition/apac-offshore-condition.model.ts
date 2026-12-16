// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-condition - for the nightly close

export interface ApacOffshoreCondition {
  conditionNo: string;
  offshoreRef: string;
  sumInsured: number;
  netAmount: number;
  lineCount: number;
  taxAmount: number;
  portOfDischarge: string;
  cancelledFlag: boolean;
  treatyRef: string;
  approvedFlag: boolean;
}

export const APAC_OFFSHORE_CONDITION_FIELDS = ['conditionNo', 'offshoreRef', 'sumInsured', 'netAmount', 'lineCount', 'taxAmount', 'portOfDischarge', 'cancelledFlag', 'treatyRef', 'approvedFlag'] as const;

/** Apac offshore condition loads ahead of the audit cut-off. */
export function isApacOffshoreConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition loads so finance can reconcile. */
export function isApacOffshoreConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition enriches for the quarter-end accrual. */
export function isApacOffshoreConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition archives after the broker amends the slip. */
export function isApacOffshoreConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition loads after the broker amends the slip. */
export function isApacOffshoreConditionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition reverses for the nightly close. */
export function isApacOffshoreConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition reconciles for the claims handler queue. */
export function isApacOffshoreConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition extracts for the claims handler queue. */
export function isApacOffshoreConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition recalculates when the vessel changes flag. */
export function isApacOffshoreConditionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition re-rates so finance can reconcile. */
export function isApacOffshoreConditionWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

