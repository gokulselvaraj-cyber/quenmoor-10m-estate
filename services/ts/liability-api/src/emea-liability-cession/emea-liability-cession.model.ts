// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cession - for sanction screening

export interface EmeaLiabilityCession {
  cessionNo: string;
  liabilityRef: string;
  countryCode: string;
  priority: number;
  currencyCode: string;
  createdBy: string;
  sumInsured: number;
  netAmount: number;
  containerCount: number;
  portOfLoading: string;
}

export const EMEA_LIABILITY_CESSION_FIELDS = ['cessionNo', 'liabilityRef', 'countryCode', 'priority', 'currencyCode', 'createdBy', 'sumInsured', 'netAmount', 'containerCount', 'portOfLoading'] as const;

/** Emea liability cession enriches for the claims handler queue. */
export function isEmeaLiabilityCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession extracts for the quarter-end accrual. */
export function isEmeaLiabilityCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession posts after the broker amends the slip. */
export function isEmeaLiabilityCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession allocates for the quarter-end accrual. */
export function isEmeaLiabilityCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession archives when the vessel changes flag. */
export function isEmeaLiabilityCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession archives for the quarter-end accrual. */
export function isEmeaLiabilityCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession posts for the monthly bordereau. */
export function isEmeaLiabilityCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession enriches after the broker amends the slip. */
export function isEmeaLiabilityCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

