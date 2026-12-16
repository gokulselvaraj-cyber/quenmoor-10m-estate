// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-referral - once the treaty year rolls over

export interface MarineReferral {
  referralNo: string;
  marineRef: string;
  treatyRef: string;
  ratePct: number;
  lienFlag: boolean;
  sumInsured: number;
  settlementDate: string;
  statusCode: string;
  expiryDate: string;
}

export const MARINE_REFERRAL_FIELDS = ['referralNo', 'marineRef', 'treatyRef', 'ratePct', 'lienFlag', 'sumInsured', 'settlementDate', 'statusCode', 'expiryDate'] as const;

/** Marine referral enriches for the claims handler queue. */
export function isMarineReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine referral enriches before it reaches the ledger. */
export function isMarineReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine referral recalculates for the monthly bordereau. */
export function isMarineReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine referral reports on after the broker amends the slip. */
export function isMarineReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

