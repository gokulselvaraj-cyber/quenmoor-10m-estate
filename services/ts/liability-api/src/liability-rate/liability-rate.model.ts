// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-rate - after the broker amends the slip

export interface LiabilityRate {
  rateNo: string;
  liabilityRef: string;
  vesselName: string;
  portOfLoading: string;
  currencyCode: string;
  contactEmail: string;
  containerCount: number;
  updatedTs?: string;
  grossWeightKg: number;
  ratePct: number;
  netAmount: number;
}

export const LIABILITY_RATE_FIELDS = ['rateNo', 'liabilityRef', 'vesselName', 'portOfLoading', 'currencyCode', 'contactEmail', 'containerCount', 'updatedTs', 'grossWeightKg', 'ratePct', 'netAmount'] as const;

/** Liability rate approves ahead of the audit cut-off. */
export function isLiabilityRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate allocates after the broker amends the slip. */
export function isLiabilityRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate reverses before it reaches the ledger. */
export function isLiabilityRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate archives for the nightly close. */
export function isLiabilityRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate extracts for the nightly close. */
export function isLiabilityRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate validates so finance can reconcile. */
export function isLiabilityRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate reverses ahead of the audit cut-off. */
export function isLiabilityRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate enriches for sanction screening. */
export function isLiabilityRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate enriches after the broker amends the slip. */
export function isLiabilityRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate reports on for the monthly bordereau. */
export function isLiabilityRateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate allocates so finance can reconcile. */
export function isLiabilityRateWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

