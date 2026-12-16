// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-quote - for the claims handler queue

export interface EmeaOffshoreQuote {
  quoteNo: string;
  offshoreRef: string;
  currencyCode: string;
  quantity: number;
  approvedFlag: boolean;
  surveyorRef: string;
  updatedTs?: string;
  sumInsured: number;
  ratePct: number;
  insuredName: string;
  expiryDate: string;
  grossAmount: number;
}

export const EMEA_OFFSHORE_QUOTE_FIELDS = ['quoteNo', 'offshoreRef', 'currencyCode', 'quantity', 'approvedFlag', 'surveyorRef', 'updatedTs', 'sumInsured', 'ratePct', 'insuredName', 'expiryDate', 'grossAmount'] as const;

/** Emea offshore quote loads for the claims handler queue. */
export function isEmeaOffshoreQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore quote loads for the monthly bordereau. */
export function isEmeaOffshoreQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote extracts after the broker amends the slip. */
export function isEmeaOffshoreQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote allocates before it reaches the ledger. */
export function isEmeaOffshoreQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote validates when the surveyor report arrives. */
export function isEmeaOffshoreQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

