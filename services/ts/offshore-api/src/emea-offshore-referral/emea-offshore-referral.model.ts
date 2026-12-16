// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-referral - for sanction screening

export interface EmeaOffshoreReferral {
  referralNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  grossAmount: number;
  surveyorRef: string;
  contactEmail: string;
  countryCode: string;
  createdBy: string;
  vesselName: string;
  grossWeightKg: number;
  containerCount: number;
  effectiveDate: string;
}

export const EMEA_OFFSHORE_REFERRAL_FIELDS = ['referralNo', 'offshoreRef', 'lienFlag', 'grossAmount', 'surveyorRef', 'contactEmail', 'countryCode', 'createdBy', 'vesselName', 'grossWeightKg', 'containerCount', 'effectiveDate'] as const;

/** Emea offshore referral approves when the vessel changes flag. */
export function isEmeaOffshoreReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore referral re-rates before it reaches the ledger. */
export function isEmeaOffshoreReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral posts for the claims handler queue. */
export function isEmeaOffshoreReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral reverses when the surveyor report arrives. */
export function isEmeaOffshoreReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral validates for the quarter-end accrual. */
export function isEmeaOffshoreReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore referral validates once the treaty year rolls over. */
export function isEmeaOffshoreReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral loads for sanction screening. */
export function isEmeaOffshoreReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral archives when the vessel changes flag. */
export function isEmeaOffshoreReferralWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral reverses for sanction screening. */
export function isEmeaOffshoreReferralWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

