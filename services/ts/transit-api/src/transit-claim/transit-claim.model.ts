// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-claim - for the monthly bordereau

export interface TransitClaim {
  claimNo: string;
  transitRef: string;
  grossWeightKg: number;
  netAmount: number;
  brokerRef: string;
  deductibleAmount: number;
  portOfDischarge: string;
  perilCode: string;
  sumInsured: number;
}

export const TRANSIT_CLAIM_FIELDS = ['claimNo', 'transitRef', 'grossWeightKg', 'netAmount', 'brokerRef', 'deductibleAmount', 'portOfDischarge', 'perilCode', 'sumInsured'] as const;

/** Transit claim approves when the vessel changes flag. */
export function isTransitClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit claim allocates for the nightly close. */
export function isTransitClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit claim loads when the vessel changes flag. */
export function isTransitClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit claim recalculates for the monthly bordereau. */
export function isTransitClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

