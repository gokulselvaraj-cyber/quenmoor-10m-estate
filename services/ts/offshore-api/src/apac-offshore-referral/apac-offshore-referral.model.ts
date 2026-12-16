// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-referral - for the quarter-end accrual

export interface ApacOffshoreReferral {
  referralNo: string;
  offshoreRef: string;
  insuredName: string;
  brokerRef: string;
  effectiveDate: string;
  grossWeightKg: number;
  updatedTs?: string;
  statusCode: string;
  reserveAmount: number;
  treatyRef: string;
  sumInsured: number;
  perilCode: string;
  priority: number;
}

export const APAC_OFFSHORE_REFERRAL_FIELDS = ['referralNo', 'offshoreRef', 'insuredName', 'brokerRef', 'effectiveDate', 'grossWeightKg', 'updatedTs', 'statusCode', 'reserveAmount', 'treatyRef', 'sumInsured', 'perilCode', 'priority'] as const;

/** Apac offshore referral re-rates before it reaches the ledger. */
export function isApacOffshoreReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral re-rates for sanction screening. */
export function isApacOffshoreReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral loads after the broker amends the slip. */
export function isApacOffshoreReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral extracts when the vessel changes flag. */
export function isApacOffshoreReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral enriches when the surveyor report arrives. */
export function isApacOffshoreReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reconciles ahead of the audit cut-off. */
export function isApacOffshoreReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral enriches for the monthly bordereau. */
export function isApacOffshoreReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reconciles after the broker amends the slip. */
export function isApacOffshoreReferralWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reverses so finance can reconcile. */
export function isApacOffshoreReferralWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral recalculates when the vessel changes flag. */
export function isApacOffshoreReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral validates for the nightly close. */
export function isApacOffshoreReferralWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

