// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-claim - for the monthly bordereau

export interface LiabilityClaim {
  claimNo: string;
  liabilityRef: string;
  taxAmount: number;
  createdBy: string;
  portOfLoading: string;
  currencyCode: string;
  insuredName: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  contactEmail: string;
  settlementDate: string;
  cargoClass: string;
  grossWeightKg: number;
  countryCode: string;
}

export const LIABILITY_CLAIM_FIELDS = ['claimNo', 'liabilityRef', 'taxAmount', 'createdBy', 'portOfLoading', 'currencyCode', 'insuredName', 'cancelledFlag', 'reserveAmount', 'contactEmail', 'settlementDate', 'cargoClass', 'grossWeightKg', 'countryCode'] as const;

/** Liability claim reports on after the broker amends the slip. */
export function isLiabilityClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim screens when the surveyor report arrives. */
export function isLiabilityClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability claim re-rates for the nightly close. */
export function isLiabilityClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim reconciles before it reaches the ledger. */
export function isLiabilityClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim reverses for the quarter-end accrual. */
export function isLiabilityClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

