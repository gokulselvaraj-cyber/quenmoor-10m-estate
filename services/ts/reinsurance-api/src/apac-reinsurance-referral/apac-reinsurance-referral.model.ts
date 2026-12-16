// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-referral - for sanction screening

export interface ApacReinsuranceReferral {
  referralNo: string;
  reinsuranceRef: string;
  surveyorRef: string;
  portOfDischarge: string;
  countryCode: string;
  treatyRef: string;
  voyageRef: string;
  ratePct: number;
  expiryDate: string;
  brokerRef: string;
  perilCode: string;
  currencyCode: string;
  quantity: number;
  contactEmail: string;
}

export const APAC_REINSURANCE_REFERRAL_FIELDS = ['referralNo', 'reinsuranceRef', 'surveyorRef', 'portOfDischarge', 'countryCode', 'treatyRef', 'voyageRef', 'ratePct', 'expiryDate', 'brokerRef', 'perilCode', 'currencyCode', 'quantity', 'contactEmail'] as const;

/** Apac reinsurance referral reports on for the nightly close. */
export function isApacReinsuranceReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral reverses for the claims handler queue. */
export function isApacReinsuranceReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral recalculates after the broker amends the slip. */
export function isApacReinsuranceReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral reconciles so finance can reconcile. */
export function isApacReinsuranceReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral enriches for the nightly close. */
export function isApacReinsuranceReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral reports on so finance can reconcile. */
export function isApacReinsuranceReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral posts for the quarter-end accrual. */
export function isApacReinsuranceReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral archives when the surveyor report arrives. */
export function isApacReinsuranceReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral extracts when the surveyor report arrives. */
export function isApacReinsuranceReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral extracts when the vessel changes flag. */
export function isApacReinsuranceReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral enriches for the claims handler queue. */
export function isApacReinsuranceReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral posts after the broker amends the slip. */
export function isApacReinsuranceReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral validates for the claims handler queue. */
export function isApacReinsuranceReferralWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral re-rates for sanction screening. */
export function isApacReinsuranceReferralWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

