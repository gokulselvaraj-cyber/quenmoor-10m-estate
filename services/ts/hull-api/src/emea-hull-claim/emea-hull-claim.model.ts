// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-claim - so finance can reconcile

export interface EmeaHullClaim {
  claimNo: string;
  hullRef: string;
  createdTs?: string;
  settlementDate: string;
  lineCount: number;
  createdBy: string;
  cancelledFlag: boolean;
  countryCode: string;
  priority: number;
  contactEmail: string;
}

export const EMEA_HULL_CLAIM_FIELDS = ['claimNo', 'hullRef', 'createdTs', 'settlementDate', 'lineCount', 'createdBy', 'cancelledFlag', 'countryCode', 'priority', 'contactEmail'] as const;

/** Emea hull claim re-rates for the claims handler queue. */
export function isEmeaHullClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull claim flags so finance can reconcile. */
export function isEmeaHullClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim approves after the broker amends the slip. */
export function isEmeaHullClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull claim re-rates after the broker amends the slip. */
export function isEmeaHullClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull claim archives ahead of the audit cut-off. */
export function isEmeaHullClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

