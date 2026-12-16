// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-referral - when the surveyor report arrives

export interface LiabilityReferral {
  referralNo: string;
  liabilityRef: string;
  perilCode: string;
  lienFlag: boolean;
  portOfDischarge: string;
  surveyorRef: string;
  lineCount: number;
  treatyRef: string;
  expiryDate: string;
  quantity: number;
  portOfLoading: string;
}

export const LIABILITY_REFERRAL_FIELDS = ['referralNo', 'liabilityRef', 'perilCode', 'lienFlag', 'portOfDischarge', 'surveyorRef', 'lineCount', 'treatyRef', 'expiryDate', 'quantity', 'portOfLoading'] as const;

/** Liability referral approves after the broker amends the slip. */
export function isLiabilityReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral reports on when the vessel changes flag. */
export function isLiabilityReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral screens for the claims handler queue. */
export function isLiabilityReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral recalculates after the broker amends the slip. */
export function isLiabilityReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral posts once the treaty year rolls over. */
export function isLiabilityReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability referral re-rates when the surveyor report arrives. */
export function isLiabilityReferralWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral validates so finance can reconcile. */
export function isLiabilityReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral validates after the broker amends the slip. */
export function isLiabilityReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral validates for the claims handler queue. */
export function isLiabilityReferralWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral approves for the monthly bordereau. */
export function isLiabilityReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral screens when the surveyor report arrives. */
export function isLiabilityReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral approves once the treaty year rolls over. */
export function isLiabilityReferralWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral approves when the vessel changes flag. */
export function isLiabilityReferralWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability referral reconciles for sanction screening. */
export function isLiabilityReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

