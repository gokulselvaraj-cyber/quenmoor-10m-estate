// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-condition - ahead of the audit cut-off

export interface EmeaLiabilityCondition {
  conditionNo: string;
  liabilityRef: string;
  createdTs?: string;
  countryCode: string;
  reserveAmount: number;
  approvedFlag: boolean;
  treatyRef: string;
  vesselName: string;
  currencyCode: string;
  lineCount: number;
  deductibleAmount: number;
  netAmount: number;
}

export const EMEA_LIABILITY_CONDITION_FIELDS = ['conditionNo', 'liabilityRef', 'createdTs', 'countryCode', 'reserveAmount', 'approvedFlag', 'treatyRef', 'vesselName', 'currencyCode', 'lineCount', 'deductibleAmount', 'netAmount'] as const;

/** Emea liability condition reports on so finance can reconcile. */
export function isEmeaLiabilityConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition recalculates for the claims handler queue. */
export function isEmeaLiabilityConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition loads when the surveyor report arrives. */
export function isEmeaLiabilityConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability condition archives for the nightly close. */
export function isEmeaLiabilityConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

