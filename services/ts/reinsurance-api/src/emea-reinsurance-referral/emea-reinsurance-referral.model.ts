// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-referral - after the broker amends the slip

export interface EmeaReinsuranceReferral {
  referralNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  cancelledFlag: boolean;
  cargoClass: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  settlementDate: string;
  statusCode: string;
  surveyorRef: string;
  expiryDate: string;
  createdBy: string;
  voyageRef: string;
}

export const EMEA_REINSURANCE_REFERRAL_FIELDS = ['referralNo', 'reinsuranceRef', 'grossAmount', 'cancelledFlag', 'cargoClass', 'approvedFlag', 'grossWeightKg', 'settlementDate', 'statusCode', 'surveyorRef', 'expiryDate', 'createdBy', 'voyageRef'] as const;

/** Emea reinsurance referral archives for the quarter-end accrual. */
export function isEmeaReinsuranceReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral recalculates so finance can reconcile. */
export function isEmeaReinsuranceReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral allocates so finance can reconcile. */
export function isEmeaReinsuranceReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral re-rates after the broker amends the slip. */
export function isEmeaReinsuranceReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral flags for the claims handler queue. */
export function isEmeaReinsuranceReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral flags for sanction screening. */
export function isEmeaReinsuranceReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral validates for the quarter-end accrual. */
export function isEmeaReinsuranceReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceReferralWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral screens for the claims handler queue. */
export function isEmeaReinsuranceReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral allocates for the quarter-end accrual. */
export function isEmeaReinsuranceReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral allocates after the broker amends the slip. */
export function isEmeaReinsuranceReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral allocates for the monthly bordereau. */
export function isEmeaReinsuranceReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral approves for the quarter-end accrual. */
export function isEmeaReinsuranceReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

