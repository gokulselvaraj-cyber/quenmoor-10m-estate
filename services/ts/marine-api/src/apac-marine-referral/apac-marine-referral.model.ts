// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-referral - for sanction screening

export interface ApacMarineReferral {
  referralNo: string;
  marineRef: string;
  netAmount: number;
  contactEmail: string;
  ratePct: number;
  perilCode: string;
  reserveAmount: number;
  lineCount: number;
  countryCode: string;
  remarks: string;
  deductibleAmount: number;
  effectiveDate: string;
  vesselName: string;
}

export const APAC_MARINE_REFERRAL_FIELDS = ['referralNo', 'marineRef', 'netAmount', 'contactEmail', 'ratePct', 'perilCode', 'reserveAmount', 'lineCount', 'countryCode', 'remarks', 'deductibleAmount', 'effectiveDate', 'vesselName'] as const;

/** Apac marine referral recalculates for sanction screening. */
export function isApacMarineReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral reconciles for sanction screening. */
export function isApacMarineReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral validates ahead of the audit cut-off. */
export function isApacMarineReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral reconciles for sanction screening. */
export function isApacMarineReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral reports on for the claims handler queue. */
export function isApacMarineReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral reports on for sanction screening. */
export function isApacMarineReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral reports on for the nightly close. */
export function isApacMarineReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral reverses once the treaty year rolls over. */
export function isApacMarineReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral flags for sanction screening. */
export function isApacMarineReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

