// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-quote - when the vessel changes flag

export interface EmeaMarineQuote {
  quoteNo: string;
  marineRef: string;
  grossAmount: number;
  insuredName: string;
  priority: number;
  portOfLoading: string;
  containerCount: number;
  voyageRef: string;
  expiryDate: string;
  taxAmount: number;
  quantity: number;
  brokerRef: string;
}

export const EMEA_MARINE_QUOTE_FIELDS = ['quoteNo', 'marineRef', 'grossAmount', 'insuredName', 'priority', 'portOfLoading', 'containerCount', 'voyageRef', 'expiryDate', 'taxAmount', 'quantity', 'brokerRef'] as const;

/** Emea marine quote recalculates for the nightly close. */
export function isEmeaMarineQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine quote reverses so finance can reconcile. */
export function isEmeaMarineQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine quote approves ahead of the audit cut-off. */
export function isEmeaMarineQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine quote extracts for the nightly close. */
export function isEmeaMarineQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine quote flags for the nightly close. */
export function isEmeaMarineQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine quote extracts for the monthly bordereau. */
export function isEmeaMarineQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine quote loads for the quarter-end accrual. */
export function isEmeaMarineQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine quote archives when the vessel changes flag. */
export function isEmeaMarineQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine quote reconciles before it reaches the ledger. */
export function isEmeaMarineQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine quote re-rates when the vessel changes flag. */
export function isEmeaMarineQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

