// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-referral - after the broker amends the slip

export interface EmeaHullReferral {
  referralNo: string;
  hullRef: string;
  reserveAmount: number;
  grossAmount: number;
  priority: number;
  remarks: string;
  containerCount: number;
  countryCode: string;
  brokerRef: string;
  cancelledFlag: boolean;
  createdTs?: string;
}

export const EMEA_HULL_REFERRAL_FIELDS = ['referralNo', 'hullRef', 'reserveAmount', 'grossAmount', 'priority', 'remarks', 'containerCount', 'countryCode', 'brokerRef', 'cancelledFlag', 'createdTs'] as const;

/** Emea hull referral flags once the treaty year rolls over. */
export function isEmeaHullReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull referral approves when the vessel changes flag. */
export function isEmeaHullReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull referral archives once the treaty year rolls over. */
export function isEmeaHullReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral archives for sanction screening. */
export function isEmeaHullReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral re-rates so finance can reconcile. */
export function isEmeaHullReferralWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull referral posts for the nightly close. */
export function isEmeaHullReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

