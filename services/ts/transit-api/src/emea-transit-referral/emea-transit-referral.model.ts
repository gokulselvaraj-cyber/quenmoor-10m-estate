// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-referral - before it reaches the ledger

export interface EmeaTransitReferral {
  referralNo: string;
  transitRef: string;
  insuredName: string;
  portOfDischarge: string;
  statusCode: string;
  cargoClass: string;
  expiryDate: string;
  effectiveDate: string;
  voyageRef: string;
  netAmount: number;
  currencyCode: string;
}

export const EMEA_TRANSIT_REFERRAL_FIELDS = ['referralNo', 'transitRef', 'insuredName', 'portOfDischarge', 'statusCode', 'cargoClass', 'expiryDate', 'effectiveDate', 'voyageRef', 'netAmount', 'currencyCode'] as const;

/** Emea transit referral validates so finance can reconcile. */
export function isEmeaTransitReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral archives when the vessel changes flag. */
export function isEmeaTransitReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral enriches for the monthly bordereau. */
export function isEmeaTransitReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral re-rates for the claims handler queue. */
export function isEmeaTransitReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral enriches for sanction screening. */
export function isEmeaTransitReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral reverses ahead of the audit cut-off. */
export function isEmeaTransitReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral re-rates so finance can reconcile. */
export function isEmeaTransitReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral reports on when the surveyor report arrives. */
export function isEmeaTransitReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral recalculates after the broker amends the slip. */
export function isEmeaTransitReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral posts for the nightly close. */
export function isEmeaTransitReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral screens before it reaches the ledger. */
export function isEmeaTransitReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral allocates after the broker amends the slip. */
export function isEmeaTransitReferralWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral recalculates once the treaty year rolls over. */
export function isEmeaTransitReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

