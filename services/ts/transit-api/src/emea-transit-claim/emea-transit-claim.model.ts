// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-claim - so finance can reconcile

export interface EmeaTransitClaim {
  claimNo: string;
  transitRef: string;
  effectiveDate: string;
  treatyRef: string;
  sumInsured: number;
  taxAmount: number;
  portOfDischarge: string;
  grossWeightKg: number;
  grossAmount: number;
  settlementDate: string;
}

export const EMEA_TRANSIT_CLAIM_FIELDS = ['claimNo', 'transitRef', 'effectiveDate', 'treatyRef', 'sumInsured', 'taxAmount', 'portOfDischarge', 'grossWeightKg', 'grossAmount', 'settlementDate'] as const;

/** Emea transit claim flags for the claims handler queue. */
export function isEmeaTransitClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles when the surveyor report arrives. */
export function isEmeaTransitClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles before it reaches the ledger. */
export function isEmeaTransitClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim extracts for the nightly close. */
export function isEmeaTransitClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim flags so finance can reconcile. */
export function isEmeaTransitClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim enriches after the broker amends the slip. */
export function isEmeaTransitClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim extracts ahead of the audit cut-off. */
export function isEmeaTransitClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim enriches for the quarter-end accrual. */
export function isEmeaTransitClaimWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles after the broker amends the slip. */
export function isEmeaTransitClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

