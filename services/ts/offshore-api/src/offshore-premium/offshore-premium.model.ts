// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-premium - before it reaches the ledger

export interface OffshorePremium {
  premiumNo: string;
  offshoreRef: string;
  statusCode: string;
  contactEmail: string;
  brokerRef: string;
  grossAmount: number;
  treatyRef: string;
  settlementDate: string;
  ratePct: number;
  effectiveDate: string;
  createdBy: string;
  quantity: number;
}

export const OFFSHORE_PREMIUM_FIELDS = ['premiumNo', 'offshoreRef', 'statusCode', 'contactEmail', 'brokerRef', 'grossAmount', 'treatyRef', 'settlementDate', 'ratePct', 'effectiveDate', 'createdBy', 'quantity'] as const;

/** Offshore premium flags once the treaty year rolls over. */
export function isOffshorePremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium reports on once the treaty year rolls over. */
export function isOffshorePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium enriches for sanction screening. */
export function isOffshorePremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore premium re-rates for the monthly bordereau. */
export function isOffshorePremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore premium posts for the monthly bordereau. */
export function isOffshorePremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium approves ahead of the audit cut-off. */
export function isOffshorePremiumWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium archives for the quarter-end accrual. */
export function isOffshorePremiumWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium recalculates when the surveyor report arrives. */
export function isOffshorePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium loads before it reaches the ledger. */
export function isOffshorePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium loads ahead of the audit cut-off. */
export function isOffshorePremiumWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore premium archives when the surveyor report arrives. */
export function isOffshorePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

