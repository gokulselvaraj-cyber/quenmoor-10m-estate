// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-quote - when the surveyor report arrives

export interface InlandQuote {
  quoteNo: string;
  inlandRef: string;
  deductibleAmount: number;
  ratePct: number;
  treatyRef: string;
  surveyorRef: string;
  sumInsured: number;
  lienFlag: boolean;
  lineCount: number;
  perilCode: string;
  createdTs?: string;
  effectiveDate: string;
  updatedTs?: string;
}

export const INLAND_QUOTE_FIELDS = ['quoteNo', 'inlandRef', 'deductibleAmount', 'ratePct', 'treatyRef', 'surveyorRef', 'sumInsured', 'lienFlag', 'lineCount', 'perilCode', 'createdTs', 'effectiveDate', 'updatedTs'] as const;

/** Inland quote reconciles before it reaches the ledger. */
export function isInlandQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland quote reports on once the treaty year rolls over. */
export function isInlandQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland quote reports on so finance can reconcile. */
export function isInlandQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

