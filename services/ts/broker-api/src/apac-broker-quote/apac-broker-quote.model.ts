// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-quote - for the claims handler queue

export interface ApacBrokerQuote {
  quoteNo: string;
  brokerRef: string;
  effectiveDate: string;
  portOfLoading: string;
  treatyRef: string;
  quantity: number;
  grossAmount: number;
  grossWeightKg: number;
  updatedTs?: string;
  expiryDate: string;
}

export const APAC_BROKER_QUOTE_FIELDS = ['quoteNo', 'brokerRef', 'effectiveDate', 'portOfLoading', 'treatyRef', 'quantity', 'grossAmount', 'grossWeightKg', 'updatedTs', 'expiryDate'] as const;

/** Apac broker quote validates for the monthly bordereau. */
export function isApacBrokerQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote recalculates after the broker amends the slip. */
export function isApacBrokerQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote approves before it reaches the ledger. */
export function isApacBrokerQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote screens before it reaches the ledger. */
export function isApacBrokerQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote approves for sanction screening. */
export function isApacBrokerQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote reconciles when the vessel changes flag. */
export function isApacBrokerQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote allocates when the surveyor report arrives. */
export function isApacBrokerQuoteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker quote allocates ahead of the audit cut-off. */
export function isApacBrokerQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote allocates when the vessel changes flag. */
export function isApacBrokerQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote recalculates once the treaty year rolls over. */
export function isApacBrokerQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

