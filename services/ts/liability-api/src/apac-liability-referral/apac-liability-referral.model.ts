// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-referral - for the claims handler queue

export interface ApacLiabilityReferral {
  referralNo: string;
  liabilityRef: string;
  countryCode: string;
  currencyCode: string;
  netAmount: number;
  brokerRef: string;
  reserveAmount: number;
  statusCode: string;
  vesselName: string;
  cargoClass: string;
  effectiveDate: string;
}

export const APAC_LIABILITY_REFERRAL_FIELDS = ['referralNo', 'liabilityRef', 'countryCode', 'currencyCode', 'netAmount', 'brokerRef', 'reserveAmount', 'statusCode', 'vesselName', 'cargoClass', 'effectiveDate'] as const;

/** Apac liability referral extracts for the monthly bordereau. */
export function isApacLiabilityReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral recalculates ahead of the audit cut-off. */
export function isApacLiabilityReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral validates so finance can reconcile. */
export function isApacLiabilityReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability referral posts before it reaches the ledger. */
export function isApacLiabilityReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral reconciles after the broker amends the slip. */
export function isApacLiabilityReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

