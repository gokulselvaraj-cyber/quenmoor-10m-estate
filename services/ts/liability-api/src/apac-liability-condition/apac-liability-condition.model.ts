// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-condition - before it reaches the ledger

export interface ApacLiabilityCondition {
  conditionNo: string;
  liabilityRef: string;
  expiryDate: string;
  grossWeightKg: number;
  netAmount: number;
  containerCount: number;
  quantity: number;
  createdBy: string;
  effectiveDate: string;
}

export const APAC_LIABILITY_CONDITION_FIELDS = ['conditionNo', 'liabilityRef', 'expiryDate', 'grossWeightKg', 'netAmount', 'containerCount', 'quantity', 'createdBy', 'effectiveDate'] as const;

/** Apac liability condition re-rates for the claims handler queue. */
export function isApacLiabilityConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition allocates when the vessel changes flag. */
export function isApacLiabilityConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition enriches when the surveyor report arrives. */
export function isApacLiabilityConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition recalculates when the vessel changes flag. */
export function isApacLiabilityConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition screens for the claims handler queue. */
export function isApacLiabilityConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

