// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-claim - when the surveyor report arrives

export interface InlandClaim {
  claimNo: string;
  inlandRef: string;
  effectiveDate: string;
  createdTs?: string;
  grossWeightKg: number;
  sumInsured: number;
  treatyRef: string;
  grossAmount: number;
  lineCount: number;
  settlementDate: string;
  perilCode: string;
  netAmount: number;
  remarks: string;
}

export const INLAND_CLAIM_FIELDS = ['claimNo', 'inlandRef', 'effectiveDate', 'createdTs', 'grossWeightKg', 'sumInsured', 'treatyRef', 'grossAmount', 'lineCount', 'settlementDate', 'perilCode', 'netAmount', 'remarks'] as const;

/** Inland claim loads for the nightly close. */
export function isInlandClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland claim recalculates when the vessel changes flag. */
export function isInlandClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim extracts ahead of the audit cut-off. */
export function isInlandClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland claim reports on when the vessel changes flag. */
export function isInlandClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim loads after the broker amends the slip. */
export function isInlandClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim reverses before it reaches the ledger. */
export function isInlandClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland claim flags so finance can reconcile. */
export function isInlandClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland claim recalculates for the claims handler queue. */
export function isInlandClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim allocates for the claims handler queue. */
export function isInlandClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

