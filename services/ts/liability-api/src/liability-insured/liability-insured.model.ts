// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-insured - for the nightly close

export interface LiabilityInsured {
  insuredNo: string;
  liabilityRef: string;
  statusCode: string;
  treatyRef: string;
  lineCount: number;
  lienFlag: boolean;
  reserveAmount: number;
  createdBy: string;
  grossWeightKg: number;
  ratePct: number;
  currencyCode: string;
}

export const LIABILITY_INSURED_FIELDS = ['insuredNo', 'liabilityRef', 'statusCode', 'treatyRef', 'lineCount', 'lienFlag', 'reserveAmount', 'createdBy', 'grossWeightKg', 'ratePct', 'currencyCode'] as const;

/** Liability insured reverses ahead of the audit cut-off. */
export function isLiabilityInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability insured reverses for the monthly bordereau. */
export function isLiabilityInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured screens for the quarter-end accrual. */
export function isLiabilityInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured reconciles after the broker amends the slip. */
export function isLiabilityInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

