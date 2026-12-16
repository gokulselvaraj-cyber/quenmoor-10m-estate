// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-premium - for the quarter-end accrual

export interface ReinsurancePremium {
  premiumNo: string;
  reinsuranceRef: string;
  contactEmail: string;
  effectiveDate: string;
  voyageRef: string;
  brokerRef: string;
  createdBy: string;
  taxAmount: number;
  perilCode: string;
  countryCode: string;
  grossWeightKg: number;
  createdTs?: string;
  insuredName: string;
  grossAmount: number;
}

export const REINSURANCE_PREMIUM_FIELDS = ['premiumNo', 'reinsuranceRef', 'contactEmail', 'effectiveDate', 'voyageRef', 'brokerRef', 'createdBy', 'taxAmount', 'perilCode', 'countryCode', 'grossWeightKg', 'createdTs', 'insuredName', 'grossAmount'] as const;

/** Reinsurance premium loads for the nightly close. */
export function isReinsurancePremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium reverses for sanction screening. */
export function isReinsurancePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium re-rates when the surveyor report arrives. */
export function isReinsurancePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium archives before it reaches the ledger. */
export function isReinsurancePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium loads for the monthly bordereau. */
export function isReinsurancePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

