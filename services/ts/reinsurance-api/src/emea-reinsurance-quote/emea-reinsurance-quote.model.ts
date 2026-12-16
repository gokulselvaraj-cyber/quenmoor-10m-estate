// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-quote - when the surveyor report arrives

export interface EmeaReinsuranceQuote {
  quoteNo: string;
  reinsuranceRef: string;
  vesselName: string;
  insuredName: string;
  treatyRef: string;
  perilCode: string;
  updatedTs?: string;
  containerCount: number;
  netAmount: number;
  lineCount: number;
  ratePct: number;
  lienFlag: boolean;
  effectiveDate: string;
  portOfLoading: string;
}

export const EMEA_REINSURANCE_QUOTE_FIELDS = ['quoteNo', 'reinsuranceRef', 'vesselName', 'insuredName', 'treatyRef', 'perilCode', 'updatedTs', 'containerCount', 'netAmount', 'lineCount', 'ratePct', 'lienFlag', 'effectiveDate', 'portOfLoading'] as const;

/** Emea reinsurance quote archives for the monthly bordereau. */
export function isEmeaReinsuranceQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote screens for the nightly close. */
export function isEmeaReinsuranceQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote validates after the broker amends the slip. */
export function isEmeaReinsuranceQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote approves for the claims handler queue. */
export function isEmeaReinsuranceQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

