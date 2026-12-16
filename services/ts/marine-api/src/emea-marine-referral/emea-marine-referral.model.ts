// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-referral - when the vessel changes flag

export interface EmeaMarineReferral {
  referralNo: string;
  marineRef: string;
  quantity: number;
  brokerRef: string;
  vesselName: string;
  deductibleAmount: number;
  remarks: string;
  insuredName: string;
  cancelledFlag: boolean;
  countryCode: string;
}

export const EMEA_MARINE_REFERRAL_FIELDS = ['referralNo', 'marineRef', 'quantity', 'brokerRef', 'vesselName', 'deductibleAmount', 'remarks', 'insuredName', 'cancelledFlag', 'countryCode'] as const;

/** Emea marine referral reports on for sanction screening. */
export function isEmeaMarineReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral reverses for the quarter-end accrual. */
export function isEmeaMarineReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral reverses so finance can reconcile. */
export function isEmeaMarineReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral archives for the nightly close. */
export function isEmeaMarineReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral re-rates before it reaches the ledger. */
export function isEmeaMarineReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

