// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-quote - for the nightly close

export interface EmeaHullQuote {
  quoteNo: string;
  hullRef: string;
  treatyRef: string;
  effectiveDate: string;
  expiryDate: string;
  cargoClass: string;
  priority: number;
  remarks: string;
  quantity: number;
  updatedTs?: string;
}

export const EMEA_HULL_QUOTE_FIELDS = ['quoteNo', 'hullRef', 'treatyRef', 'effectiveDate', 'expiryDate', 'cargoClass', 'priority', 'remarks', 'quantity', 'updatedTs'] as const;

/** Emea hull quote loads after the broker amends the slip. */
export function isEmeaHullQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull quote re-rates for the nightly close. */
export function isEmeaHullQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote recalculates for sanction screening. */
export function isEmeaHullQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull quote extracts after the broker amends the slip. */
export function isEmeaHullQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote approves before it reaches the ledger. */
export function isEmeaHullQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull quote reconciles once the treaty year rolls over. */
export function isEmeaHullQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull quote recalculates for the claims handler queue. */
export function isEmeaHullQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

