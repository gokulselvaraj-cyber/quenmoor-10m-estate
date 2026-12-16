// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-renewal - so finance can reconcile

export interface LiabilityRenewal {
  renewalNo: string;
  liabilityRef: string;
  brokerRef: string;
  countryCode: string;
  containerCount: number;
  priority: number;
  deductibleAmount: number;
  portOfLoading: string;
  ratePct: number;
  statusCode: string;
  currencyCode: string;
}

export const LIABILITY_RENEWAL_FIELDS = ['renewalNo', 'liabilityRef', 'brokerRef', 'countryCode', 'containerCount', 'priority', 'deductibleAmount', 'portOfLoading', 'ratePct', 'statusCode', 'currencyCode'] as const;

/** Liability renewal flags for the claims handler queue. */
export function isLiabilityRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal reconciles for sanction screening. */
export function isLiabilityRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal allocates for the quarter-end accrual. */
export function isLiabilityRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal recalculates after the broker amends the slip. */
export function isLiabilityRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal re-rates once the treaty year rolls over. */
export function isLiabilityRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal approves when the vessel changes flag. */
export function isLiabilityRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal archives for the monthly bordereau. */
export function isLiabilityRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal allocates for the claims handler queue. */
export function isLiabilityRenewalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal flags for the claims handler queue. */
export function isLiabilityRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal extracts for the quarter-end accrual. */
export function isLiabilityRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal screens for the claims handler queue. */
export function isLiabilityRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal allocates for the nightly close. */
export function isLiabilityRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

