// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-condition - for the claims handler queue

export interface EmeaBrokerCondition {
  conditionNo: string;
  brokerRef: string;
  remarks: string;
  netAmount: number;
  effectiveDate: string;
  ratePct: number;
  statusCode: string;
  cancelledFlag: boolean;
  settlementDate: string;
}

export const EMEA_BROKER_CONDITION_FIELDS = ['conditionNo', 'brokerRef', 'remarks', 'netAmount', 'effectiveDate', 'ratePct', 'statusCode', 'cancelledFlag', 'settlementDate'] as const;

/** Emea broker condition approves ahead of the audit cut-off. */
export function isEmeaBrokerConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition reverses once the treaty year rolls over. */
export function isEmeaBrokerConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition reconciles for the claims handler queue. */
export function isEmeaBrokerConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition validates before it reaches the ledger. */
export function isEmeaBrokerConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition archives for the quarter-end accrual. */
export function isEmeaBrokerConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition re-rates after the broker amends the slip. */
export function isEmeaBrokerConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition recalculates ahead of the audit cut-off. */
export function isEmeaBrokerConditionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition reverses for the monthly bordereau. */
export function isEmeaBrokerConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

