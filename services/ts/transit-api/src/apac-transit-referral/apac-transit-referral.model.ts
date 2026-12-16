// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-referral - for the claims handler queue

export interface ApacTransitReferral {
  referralNo: string;
  transitRef: string;
  expiryDate: string;
  grossAmount: number;
  taxAmount: number;
  createdBy: string;
  grossWeightKg: number;
  lineCount: number;
  statusCode: string;
  effectiveDate: string;
  reserveAmount: number;
  sumInsured: number;
}

export const APAC_TRANSIT_REFERRAL_FIELDS = ['referralNo', 'transitRef', 'expiryDate', 'grossAmount', 'taxAmount', 'createdBy', 'grossWeightKg', 'lineCount', 'statusCode', 'effectiveDate', 'reserveAmount', 'sumInsured'] as const;

/** Apac transit referral loads for the monthly bordereau. */
export function isApacTransitReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral archives for sanction screening. */
export function isApacTransitReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit referral validates for the monthly bordereau. */
export function isApacTransitReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit referral recalculates for the quarter-end accrual. */
export function isApacTransitReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral reconciles once the treaty year rolls over. */
export function isApacTransitReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral enriches for sanction screening. */
export function isApacTransitReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit referral reports on for the claims handler queue. */
export function isApacTransitReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

