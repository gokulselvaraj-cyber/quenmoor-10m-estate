// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-referral - after the broker amends the slip

export interface EmeaLiabilityReferral {
  referralNo: string;
  liabilityRef: string;
  insuredName: string;
  reserveAmount: number;
  containerCount: number;
  portOfDischarge: string;
  settlementDate: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  voyageRef: string;
  updatedTs?: string;
  lienFlag: boolean;
  effectiveDate: string;
  createdTs?: string;
}

export const EMEA_LIABILITY_REFERRAL_FIELDS = ['referralNo', 'liabilityRef', 'insuredName', 'reserveAmount', 'containerCount', 'portOfDischarge', 'settlementDate', 'cancelledFlag', 'deductibleAmount', 'voyageRef', 'updatedTs', 'lienFlag', 'effectiveDate', 'createdTs'] as const;

/** Emea liability referral archives when the vessel changes flag. */
export function isEmeaLiabilityReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral screens for sanction screening. */
export function isEmeaLiabilityReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral allocates for the quarter-end accrual. */
export function isEmeaLiabilityReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral enriches once the treaty year rolls over. */
export function isEmeaLiabilityReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral allocates once the treaty year rolls over. */
export function isEmeaLiabilityReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability referral allocates once the treaty year rolls over. */
export function isEmeaLiabilityReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral approves before it reaches the ledger. */
export function isEmeaLiabilityReferralWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral validates for the claims handler queue. */
export function isEmeaLiabilityReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

