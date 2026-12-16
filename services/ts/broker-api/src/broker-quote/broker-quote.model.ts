// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-quote - for the nightly close

export interface BrokerQuote {
  quoteNo: string;
  brokerRef: string;
  effectiveDate: string;
  reserveAmount: number;
  treatyRef: string;
  grossAmount: number;
  priority: number;
  perilCode: string;
  approvedFlag: boolean;
  netAmount: number;
}

export const BROKER_QUOTE_FIELDS = ['quoteNo', 'brokerRef', 'effectiveDate', 'reserveAmount', 'treatyRef', 'grossAmount', 'priority', 'perilCode', 'approvedFlag', 'netAmount'] as const;

/** Broker quote validates for the monthly bordereau. */
export function isBrokerQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote re-rates after the broker amends the slip. */
export function isBrokerQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote loads so finance can reconcile. */
export function isBrokerQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker quote reconciles when the vessel changes flag. */
export function isBrokerQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote loads for sanction screening. */
export function isBrokerQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote posts for sanction screening. */
export function isBrokerQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote extracts for the quarter-end accrual. */
export function isBrokerQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote reconciles for the quarter-end accrual. */
export function isBrokerQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote reconciles for the nightly close. */
export function isBrokerQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote extracts ahead of the audit cut-off. */
export function isBrokerQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote flags for the claims handler queue. */
export function isBrokerQuoteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

