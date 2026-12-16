// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-condition - once the treaty year rolls over

export interface EmeaInlandCondition {
  conditionNo: string;
  inlandRef: string;
  lienFlag: boolean;
  settlementDate: string;
  insuredName: string;
  netAmount: number;
  currencyCode: string;
  expiryDate: string;
  ratePct: number;
  approvedFlag: boolean;
}

export const EMEA_INLAND_CONDITION_FIELDS = ['conditionNo', 'inlandRef', 'lienFlag', 'settlementDate', 'insuredName', 'netAmount', 'currencyCode', 'expiryDate', 'ratePct', 'approvedFlag'] as const;

/** Emea inland condition archives for the nightly close. */
export function isEmeaInlandConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition posts before it reaches the ledger. */
export function isEmeaInlandConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition reports on when the surveyor report arrives. */
export function isEmeaInlandConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition posts when the vessel changes flag. */
export function isEmeaInlandConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition approves before it reaches the ledger. */
export function isEmeaInlandConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

