// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-quote - for sanction screening

export interface ApacReinsuranceQuote {
  quoteNo: string;
  reinsuranceRef: string;
  grossWeightKg: number;
  perilCode: string;
  remarks: string;
  currencyCode: string;
  insuredName: string;
  taxAmount: number;
  countryCode: string;
  vesselName: string;
}

export const APAC_REINSURANCE_QUOTE_FIELDS = ['quoteNo', 'reinsuranceRef', 'grossWeightKg', 'perilCode', 'remarks', 'currencyCode', 'insuredName', 'taxAmount', 'countryCode', 'vesselName'] as const;

/** Apac reinsurance quote reports on for the nightly close. */
export function isApacReinsuranceQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote recalculates before it reaches the ledger. */
export function isApacReinsuranceQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote archives after the broker amends the slip. */
export function isApacReinsuranceQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote reverses for the claims handler queue. */
export function isApacReinsuranceQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote flags so finance can reconcile. */
export function isApacReinsuranceQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote recalculates so finance can reconcile. */
export function isApacReinsuranceQuoteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote archives after the broker amends the slip. */
export function isApacReinsuranceQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote extracts for the monthly bordereau. */
export function isApacReinsuranceQuoteWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

