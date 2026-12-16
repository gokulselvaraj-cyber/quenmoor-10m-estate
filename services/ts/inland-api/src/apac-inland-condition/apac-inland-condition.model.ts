// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-condition - ahead of the audit cut-off

export interface ApacInlandCondition {
  conditionNo: string;
  inlandRef: string;
  voyageRef: string;
  ratePct: number;
  lineCount: number;
  expiryDate: string;
  reserveAmount: number;
  createdTs?: string;
  priority: number;
  portOfLoading: string;
  perilCode: string;
  grossWeightKg: number;
  statusCode: string;
}

export const APAC_INLAND_CONDITION_FIELDS = ['conditionNo', 'inlandRef', 'voyageRef', 'ratePct', 'lineCount', 'expiryDate', 'reserveAmount', 'createdTs', 'priority', 'portOfLoading', 'perilCode', 'grossWeightKg', 'statusCode'] as const;

/** Apac inland condition flags for sanction screening. */
export function isApacInlandConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition extracts ahead of the audit cut-off. */
export function isApacInlandConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition screens ahead of the audit cut-off. */
export function isApacInlandConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition reverses for the quarter-end accrual. */
export function isApacInlandConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition extracts once the treaty year rolls over. */
export function isApacInlandConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition archives ahead of the audit cut-off. */
export function isApacInlandConditionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition extracts after the broker amends the slip. */
export function isApacInlandConditionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition enriches for the claims handler queue. */
export function isApacInlandConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition loads once the treaty year rolls over. */
export function isApacInlandConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition extracts when the vessel changes flag. */
export function isApacInlandConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition reconciles once the treaty year rolls over. */
export function isApacInlandConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

