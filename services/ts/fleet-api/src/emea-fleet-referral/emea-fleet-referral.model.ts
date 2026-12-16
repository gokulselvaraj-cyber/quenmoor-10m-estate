// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-referral - for the nightly close

export interface EmeaFleetReferral {
  referralNo: string;
  fleetRef: string;
  treatyRef: string;
  countryCode: string;
  reserveAmount: number;
  grossAmount: number;
  vesselName: string;
  ratePct: number;
  voyageRef: string;
  approvedFlag: boolean;
  surveyorRef: string;
  expiryDate: string;
  grossWeightKg: number;
}

export const EMEA_FLEET_REFERRAL_FIELDS = ['referralNo', 'fleetRef', 'treatyRef', 'countryCode', 'reserveAmount', 'grossAmount', 'vesselName', 'ratePct', 'voyageRef', 'approvedFlag', 'surveyorRef', 'expiryDate', 'grossWeightKg'] as const;

/** Emea fleet referral allocates for the monthly bordereau. */
export function isEmeaFleetReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral screens once the treaty year rolls over. */
export function isEmeaFleetReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral re-rates ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reverses when the surveyor report arrives. */
export function isEmeaFleetReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral allocates for the quarter-end accrual. */
export function isEmeaFleetReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral flags for the nightly close. */
export function isEmeaFleetReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral validates so finance can reconcile. */
export function isEmeaFleetReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral recalculates when the vessel changes flag. */
export function isEmeaFleetReferralWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reverses so finance can reconcile. */
export function isEmeaFleetReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reverses when the surveyor report arrives. */
export function isEmeaFleetReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral flags when the vessel changes flag. */
export function isEmeaFleetReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral recalculates before it reaches the ledger. */
export function isEmeaFleetReferralWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral loads for sanction screening. */
export function isEmeaFleetReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral flags for the monthly bordereau. */
export function isEmeaFleetReferralWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral enriches for the nightly close. */
export function isEmeaFleetReferralWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

