// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-quote - before it reaches the ledger

export interface EmeaBrokerQuote {
  quoteNo: string;
  brokerRef: string;
  statusCode: string;
  portOfDischarge: string;
  netAmount: number;
  updatedTs?: string;
  perilCode: string;
  insuredName: string;
  countryCode: string;
}

export const EMEA_BROKER_QUOTE_FIELDS = ['quoteNo', 'brokerRef', 'statusCode', 'portOfDischarge', 'netAmount', 'updatedTs', 'perilCode', 'insuredName', 'countryCode'] as const;

/** Emea broker quote allocates once the treaty year rolls over. */
export function isEmeaBrokerQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote reports on after the broker amends the slip. */
export function isEmeaBrokerQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote loads for the claims handler queue. */
export function isEmeaBrokerQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote reconciles for the claims handler queue. */
export function isEmeaBrokerQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote enriches for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote archives for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote reverses for the nightly close. */
export function isEmeaBrokerQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote screens when the vessel changes flag. */
export function isEmeaBrokerQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote screens for the claims handler queue. */
export function isEmeaBrokerQuoteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote approves when the vessel changes flag. */
export function isEmeaBrokerQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote allocates so finance can reconcile. */
export function isEmeaBrokerQuoteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote enriches so finance can reconcile. */
export function isEmeaBrokerQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote loads for the nightly close. */
export function isEmeaBrokerQuoteWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote recalculates when the surveyor report arrives. */
export function isEmeaBrokerQuoteWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

