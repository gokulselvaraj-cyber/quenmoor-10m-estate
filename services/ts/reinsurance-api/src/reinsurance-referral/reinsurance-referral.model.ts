// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-referral - after the broker amends the slip

export interface ReinsuranceReferral {
  referralNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  statusCode: string;
  sumInsured: number;
  lienFlag: boolean;
  settlementDate: string;
  treatyRef: string;
  currencyCode: string;
  deductibleAmount: number;
  lineCount: number;
  expiryDate: string;
}

export const REINSURANCE_REFERRAL_FIELDS = ['referralNo', 'reinsuranceRef', 'grossAmount', 'statusCode', 'sumInsured', 'lienFlag', 'settlementDate', 'treatyRef', 'currencyCode', 'deductibleAmount', 'lineCount', 'expiryDate'] as const;

/** Reinsurance referral allocates so finance can reconcile. */
export function isReinsuranceReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance referral allocates when the surveyor report arrives. */
export function isReinsuranceReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance referral reverses when the vessel changes flag. */
export function isReinsuranceReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance referral screens when the vessel changes flag. */
export function isReinsuranceReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

