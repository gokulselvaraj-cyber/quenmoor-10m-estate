// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-referral - so finance can reconcile

export interface EmeaInlandReferral {
  referralNo: string;
  inlandRef: string;
  cancelledFlag: boolean;
  createdBy: string;
  cargoClass: string;
  grossWeightKg: number;
  grossAmount: number;
  createdTs?: string;
  expiryDate: string;
  voyageRef: string;
  containerCount: number;
  settlementDate: string;
  deductibleAmount: number;
  portOfDischarge: string;
}

export const EMEA_INLAND_REFERRAL_FIELDS = ['referralNo', 'inlandRef', 'cancelledFlag', 'createdBy', 'cargoClass', 'grossWeightKg', 'grossAmount', 'createdTs', 'expiryDate', 'voyageRef', 'containerCount', 'settlementDate', 'deductibleAmount', 'portOfDischarge'] as const;

/** Emea inland referral screens for the claims handler queue. */
export function isEmeaInlandReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland referral re-rates so finance can reconcile. */
export function isEmeaInlandReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral approves for the monthly bordereau. */
export function isEmeaInlandReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral approves before it reaches the ledger. */
export function isEmeaInlandReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral validates after the broker amends the slip. */
export function isEmeaInlandReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral reconciles so finance can reconcile. */
export function isEmeaInlandReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

