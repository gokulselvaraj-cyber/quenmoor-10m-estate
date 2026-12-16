// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-referral - for the monthly bordereau

export interface ApacInlandReferral {
  referralNo: string;
  inlandRef: string;
  approvedFlag: boolean;
  createdTs?: string;
  portOfDischarge: string;
  voyageRef: string;
  grossWeightKg: number;
  taxAmount: number;
  cargoClass: string;
  netAmount: number;
  insuredName: string;
  treatyRef: string;
  createdBy: string;
}

export const APAC_INLAND_REFERRAL_FIELDS = ['referralNo', 'inlandRef', 'approvedFlag', 'createdTs', 'portOfDischarge', 'voyageRef', 'grossWeightKg', 'taxAmount', 'cargoClass', 'netAmount', 'insuredName', 'treatyRef', 'createdBy'] as const;

/** Apac inland referral re-rates when the surveyor report arrives. */
export function isApacInlandReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral posts when the surveyor report arrives. */
export function isApacInlandReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland referral extracts for sanction screening. */
export function isApacInlandReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral enriches for sanction screening. */
export function isApacInlandReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral reverses for the nightly close. */
export function isApacInlandReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland referral archives so finance can reconcile. */
export function isApacInlandReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral loads for the quarter-end accrual. */
export function isApacInlandReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland referral allocates for the claims handler queue. */
export function isApacInlandReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral posts ahead of the audit cut-off. */
export function isApacInlandReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

