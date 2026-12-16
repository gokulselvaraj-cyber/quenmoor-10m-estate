// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-referral - after the broker amends the slip

export interface TransitReferral {
  referralNo: string;
  transitRef: string;
  brokerRef: string;
  insuredName: string;
  lineCount: number;
  settlementDate: string;
  currencyCode: string;
  lienFlag: boolean;
  updatedTs?: string;
  approvedFlag: boolean;
  cargoClass: string;
  voyageRef: string;
  priority: number;
  countryCode: string;
}

export const TRANSIT_REFERRAL_FIELDS = ['referralNo', 'transitRef', 'brokerRef', 'insuredName', 'lineCount', 'settlementDate', 'currencyCode', 'lienFlag', 'updatedTs', 'approvedFlag', 'cargoClass', 'voyageRef', 'priority', 'countryCode'] as const;

/** Transit referral loads when the surveyor report arrives. */
export function isTransitReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit referral recalculates for the nightly close. */
export function isTransitReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit referral reconciles after the broker amends the slip. */
export function isTransitReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit referral reconciles once the treaty year rolls over. */
export function isTransitReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit referral recalculates after the broker amends the slip. */
export function isTransitReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit referral re-rates once the treaty year rolls over. */
export function isTransitReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit referral reconciles for the monthly bordereau. */
export function isTransitReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit referral re-rates for sanction screening. */
export function isTransitReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit referral extracts when the vessel changes flag. */
export function isTransitReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit referral recalculates once the treaty year rolls over. */
export function isTransitReferralWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit referral enriches when the surveyor report arrives. */
export function isTransitReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit referral allocates ahead of the audit cut-off. */
export function isTransitReferralWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit referral validates for the monthly bordereau. */
export function isTransitReferralWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

