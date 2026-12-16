// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-claim - once the treaty year rolls over

export interface EmeaReinsuranceClaim {
  claimNo: string;
  reinsuranceRef: string;
  portOfLoading: string;
  treatyRef: string;
  countryCode: string;
  createdTs?: string;
  vesselName: string;
  lienFlag: boolean;
  deductibleAmount: number;
  statusCode: string;
}

export const EMEA_REINSURANCE_CLAIM_FIELDS = ['claimNo', 'reinsuranceRef', 'portOfLoading', 'treatyRef', 'countryCode', 'createdTs', 'vesselName', 'lienFlag', 'deductibleAmount', 'statusCode'] as const;

/** Emea reinsurance claim loads ahead of the audit cut-off. */
export function isEmeaReinsuranceClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim loads for the claims handler queue. */
export function isEmeaReinsuranceClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim extracts for the quarter-end accrual. */
export function isEmeaReinsuranceClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim posts when the vessel changes flag. */
export function isEmeaReinsuranceClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim allocates when the vessel changes flag. */
export function isEmeaReinsuranceClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

