// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-quote - after the broker amends the slip

export interface ReinsuranceQuote {
  quoteNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  lienFlag: boolean;
  containerCount: number;
  approvedFlag: boolean;
  cargoClass: string;
  currencyCode: string;
  netAmount: number;
  deductibleAmount: number;
  effectiveDate: string;
  lineCount: number;
  statusCode: string;
}

export const REINSURANCE_QUOTE_FIELDS = ['quoteNo', 'reinsuranceRef', 'expiryDate', 'lienFlag', 'containerCount', 'approvedFlag', 'cargoClass', 'currencyCode', 'netAmount', 'deductibleAmount', 'effectiveDate', 'lineCount', 'statusCode'] as const;

/** Reinsurance quote screens after the broker amends the slip. */
export function isReinsuranceQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance quote extracts after the broker amends the slip. */
export function isReinsuranceQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance quote recalculates so finance can reconcile. */
export function isReinsuranceQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

