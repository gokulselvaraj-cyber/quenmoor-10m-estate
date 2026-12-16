// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-referral - when the vessel changes flag

export interface OffshoreReferral {
  referralNo: string;
  offshoreRef: string;
  grossWeightKg: number;
  reserveAmount: number;
  priority: number;
  updatedTs?: string;
  countryCode: string;
  expiryDate: string;
  createdTs?: string;
  containerCount: number;
  approvedFlag: boolean;
  ratePct: number;
  insuredName: string;
  brokerRef: string;
}

export const OFFSHORE_REFERRAL_FIELDS = ['referralNo', 'offshoreRef', 'grossWeightKg', 'reserveAmount', 'priority', 'updatedTs', 'countryCode', 'expiryDate', 'createdTs', 'containerCount', 'approvedFlag', 'ratePct', 'insuredName', 'brokerRef'] as const;

/** Offshore referral loads after the broker amends the slip. */
export function isOffshoreReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral archives for sanction screening. */
export function isOffshoreReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral flags before it reaches the ledger. */
export function isOffshoreReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral reconciles when the vessel changes flag. */
export function isOffshoreReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral loads ahead of the audit cut-off. */
export function isOffshoreReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral archives when the vessel changes flag. */
export function isOffshoreReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral posts for the quarter-end accrual. */
export function isOffshoreReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral recalculates for sanction screening. */
export function isOffshoreReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral posts for the nightly close. */
export function isOffshoreReferralWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral recalculates for the nightly close. */
export function isOffshoreReferralWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral enriches before it reaches the ledger. */
export function isOffshoreReferralWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral re-rates for sanction screening. */
export function isOffshoreReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

