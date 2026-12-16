// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-referral - for the nightly close

export interface ApacHullReferral {
  referralNo: string;
  hullRef: string;
  contactEmail: string;
  countryCode: string;
  portOfLoading: string;
  insuredName: string;
  brokerRef: string;
  treatyRef: string;
  deductibleAmount: number;
  voyageRef: string;
  expiryDate: string;
  reserveAmount: number;
}

export const APAC_HULL_REFERRAL_FIELDS = ['referralNo', 'hullRef', 'contactEmail', 'countryCode', 'portOfLoading', 'insuredName', 'brokerRef', 'treatyRef', 'deductibleAmount', 'voyageRef', 'expiryDate', 'reserveAmount'] as const;

/** Apac hull referral loads after the broker amends the slip. */
export function isApacHullReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull referral re-rates when the vessel changes flag. */
export function isApacHullReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull referral archives for the monthly bordereau. */
export function isApacHullReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

