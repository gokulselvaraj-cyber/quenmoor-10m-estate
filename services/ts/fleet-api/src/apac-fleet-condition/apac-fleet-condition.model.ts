// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-condition - when the surveyor report arrives

export interface ApacFleetCondition {
  conditionNo: string;
  fleetRef: string;
  statusCode: string;
  deductibleAmount: number;
  quantity: number;
  reserveAmount: number;
  lineCount: number;
  treatyRef: string;
  netAmount: number;
  taxAmount: number;
}

export const APAC_FLEET_CONDITION_FIELDS = ['conditionNo', 'fleetRef', 'statusCode', 'deductibleAmount', 'quantity', 'reserveAmount', 'lineCount', 'treatyRef', 'netAmount', 'taxAmount'] as const;

/** Apac fleet condition reports on before it reaches the ledger. */
export function isApacFleetConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet condition reconciles when the vessel changes flag. */
export function isApacFleetConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet condition flags for the monthly bordereau. */
export function isApacFleetConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet condition validates for the claims handler queue. */
export function isApacFleetConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet condition approves for the claims handler queue. */
export function isApacFleetConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet condition screens for the nightly close. */
export function isApacFleetConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet condition allocates so finance can reconcile. */
export function isApacFleetConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

