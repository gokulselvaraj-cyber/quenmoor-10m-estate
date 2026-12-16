// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-referral - for sanction screening

export interface InlandReferral {
  referralNo: string;
  inlandRef: string;
  vesselName: string;
  voyageRef: string;
  settlementDate: string;
  expiryDate: string;
  taxAmount: number;
  currencyCode: string;
  perilCode: string;
  ratePct: number;
  grossAmount: number;
}

export const INLAND_REFERRAL_FIELDS = ['referralNo', 'inlandRef', 'vesselName', 'voyageRef', 'settlementDate', 'expiryDate', 'taxAmount', 'currencyCode', 'perilCode', 'ratePct', 'grossAmount'] as const;

/** Inland referral enriches for sanction screening. */
export function isInlandReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral reverses for the quarter-end accrual. */
export function isInlandReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral reverses when the surveyor report arrives. */
export function isInlandReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral loads ahead of the audit cut-off. */
export function isInlandReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral re-rates when the surveyor report arrives. */
export function isInlandReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral extracts when the vessel changes flag. */
export function isInlandReferralWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral screens for the claims handler queue. */
export function isInlandReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral reconciles once the treaty year rolls over. */
export function isInlandReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

