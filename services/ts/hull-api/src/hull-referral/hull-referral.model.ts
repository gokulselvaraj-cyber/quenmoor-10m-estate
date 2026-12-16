// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-referral - once the treaty year rolls over

export interface HullReferral {
  referralNo: string;
  hullRef: string;
  statusCode: string;
  brokerRef: string;
  sumInsured: number;
  cargoClass: string;
  grossAmount: number;
  reserveAmount: number;
  expiryDate: string;
  createdTs?: string;
}

export const HULL_REFERRAL_FIELDS = ['referralNo', 'hullRef', 'statusCode', 'brokerRef', 'sumInsured', 'cargoClass', 'grossAmount', 'reserveAmount', 'expiryDate', 'createdTs'] as const;

/** Hull referral flags before it reaches the ledger. */
export function isHullReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull referral approves after the broker amends the slip. */
export function isHullReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral enriches for sanction screening. */
export function isHullReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull referral posts for the quarter-end accrual. */
export function isHullReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral posts when the vessel changes flag. */
export function isHullReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull referral reverses once the treaty year rolls over. */
export function isHullReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

