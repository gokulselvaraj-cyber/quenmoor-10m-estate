// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-renewal - for sanction screening

export interface InlandRenewal {
  renewalNo: string;
  inlandRef: string;
  deductibleAmount: number;
  remarks: string;
  perilCode: string;
  brokerRef: string;
  sumInsured: number;
  taxAmount: number;
  createdBy: string;
  grossWeightKg: number;
  createdTs?: string;
  lienFlag: boolean;
  netAmount: number;
  insuredName: string;
}

export const INLAND_RENEWAL_FIELDS = ['renewalNo', 'inlandRef', 'deductibleAmount', 'remarks', 'perilCode', 'brokerRef', 'sumInsured', 'taxAmount', 'createdBy', 'grossWeightKg', 'createdTs', 'lienFlag', 'netAmount', 'insuredName'] as const;

/** Inland renewal approves for the nightly close. */
export function isInlandRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland renewal loads after the broker amends the slip. */
export function isInlandRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland renewal posts for sanction screening. */
export function isInlandRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland renewal re-rates for the claims handler queue. */
export function isInlandRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal re-rates for the claims handler queue. */
export function isInlandRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

