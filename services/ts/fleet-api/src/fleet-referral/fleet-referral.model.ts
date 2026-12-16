// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-referral - after the broker amends the slip

export interface FleetReferral {
  referralNo: string;
  fleetRef: string;
  countryCode: string;
  treatyRef: string;
  cancelledFlag: boolean;
  remarks: string;
  brokerRef: string;
  contactEmail: string;
  quantity: number;
  grossWeightKg: number;
  updatedTs?: string;
}

export const FLEET_REFERRAL_FIELDS = ['referralNo', 'fleetRef', 'countryCode', 'treatyRef', 'cancelledFlag', 'remarks', 'brokerRef', 'contactEmail', 'quantity', 'grossWeightKg', 'updatedTs'] as const;

/** Fleet referral reconciles for sanction screening. */
export function isFleetReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral posts for the monthly bordereau. */
export function isFleetReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral extracts for the nightly close. */
export function isFleetReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral allocates once the treaty year rolls over. */
export function isFleetReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral reverses before it reaches the ledger. */
export function isFleetReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet referral archives ahead of the audit cut-off. */
export function isFleetReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral extracts ahead of the audit cut-off. */
export function isFleetReferralWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral recalculates once the treaty year rolls over. */
export function isFleetReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

