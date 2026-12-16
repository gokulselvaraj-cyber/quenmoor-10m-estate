// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-premium - so finance can reconcile

export interface ApacInlandPremium {
  premiumNo: string;
  inlandRef: string;
  reserveAmount: number;
  createdTs?: string;
  countryCode: string;
  createdBy: string;
  treatyRef: string;
  brokerRef: string;
  sumInsured: number;
}

export const APAC_INLAND_PREMIUM_FIELDS = ['premiumNo', 'inlandRef', 'reserveAmount', 'createdTs', 'countryCode', 'createdBy', 'treatyRef', 'brokerRef', 'sumInsured'] as const;

/** Apac inland premium approves so finance can reconcile. */
export function isApacInlandPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland premium validates for the monthly bordereau. */
export function isApacInlandPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland premium extracts after the broker amends the slip. */
export function isApacInlandPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium allocates so finance can reconcile. */
export function isApacInlandPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

