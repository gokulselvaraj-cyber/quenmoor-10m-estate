// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-referral - for the monthly bordereau

export interface EmeaCargoReferral {
  referralNo: string;
  cargoRef: string;
  approvedFlag: boolean;
  updatedTs?: string;
  settlementDate: string;
  portOfLoading: string;
  createdTs?: string;
  expiryDate: string;
  currencyCode: string;
  taxAmount: number;
}

export const EMEA_CARGO_REFERRAL_FIELDS = ['referralNo', 'cargoRef', 'approvedFlag', 'updatedTs', 'settlementDate', 'portOfLoading', 'createdTs', 'expiryDate', 'currencyCode', 'taxAmount'] as const;

/** Emea cargo referral flags ahead of the audit cut-off. */
export function isEmeaCargoReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo referral screens for the quarter-end accrual. */
export function isEmeaCargoReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral approves for sanction screening. */
export function isEmeaCargoReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral allocates ahead of the audit cut-off. */
export function isEmeaCargoReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo referral recalculates when the surveyor report arrives. */
export function isEmeaCargoReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reconciles once the treaty year rolls over. */
export function isEmeaCargoReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reconciles for the monthly bordereau. */
export function isEmeaCargoReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral extracts for the quarter-end accrual. */
export function isEmeaCargoReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

