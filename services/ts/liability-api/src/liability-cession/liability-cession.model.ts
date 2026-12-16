// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cession - for sanction screening

export interface LiabilityCession {
  cessionNo: string;
  liabilityRef: string;
  priority: number;
  brokerRef: string;
  contactEmail: string;
  sumInsured: number;
  currencyCode: string;
  netAmount: number;
  portOfDischarge: string;
}

export const LIABILITY_CESSION_FIELDS = ['cessionNo', 'liabilityRef', 'priority', 'brokerRef', 'contactEmail', 'sumInsured', 'currencyCode', 'netAmount', 'portOfDischarge'] as const;

/** Liability cession posts ahead of the audit cut-off. */
export function isLiabilityCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession enriches after the broker amends the slip. */
export function isLiabilityCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession enriches after the broker amends the slip. */
export function isLiabilityCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession validates for the monthly bordereau. */
export function isLiabilityCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession reports on for the quarter-end accrual. */
export function isLiabilityCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession reconciles once the treaty year rolls over. */
export function isLiabilityCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession reverses ahead of the audit cut-off. */
export function isLiabilityCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

