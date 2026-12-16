// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-quote - for the quarter-end accrual

export interface EmeaTransitQuote {
  quoteNo: string;
  transitRef: string;
  voyageRef: string;
  cargoClass: string;
  countryCode: string;
  perilCode: string;
  quantity: number;
  priority: number;
  taxAmount: number;
  expiryDate: string;
  sumInsured: number;
}

export const EMEA_TRANSIT_QUOTE_FIELDS = ['quoteNo', 'transitRef', 'voyageRef', 'cargoClass', 'countryCode', 'perilCode', 'quantity', 'priority', 'taxAmount', 'expiryDate', 'sumInsured'] as const;

/** Emea transit quote archives for the nightly close. */
export function isEmeaTransitQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit quote posts for the nightly close. */
export function isEmeaTransitQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit quote allocates when the vessel changes flag. */
export function isEmeaTransitQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit quote posts ahead of the audit cut-off. */
export function isEmeaTransitQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit quote recalculates for the nightly close. */
export function isEmeaTransitQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

