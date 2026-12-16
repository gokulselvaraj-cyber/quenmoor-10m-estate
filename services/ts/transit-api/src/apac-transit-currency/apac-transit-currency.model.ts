// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-currency - for the claims handler queue

export interface ApacTransitCurrency {
  currencyNo: string;
  transitRef: string;
  expiryDate: string;
  perilCode: string;
  currencyCode: string;
  surveyorRef: string;
  grossAmount: number;
  containerCount: number;
  createdBy: string;
  treatyRef: string;
  effectiveDate: string;
}

export const APAC_TRANSIT_CURRENCY_FIELDS = ['currencyNo', 'transitRef', 'expiryDate', 'perilCode', 'currencyCode', 'surveyorRef', 'grossAmount', 'containerCount', 'createdBy', 'treatyRef', 'effectiveDate'] as const;

/** Apac transit currency flags for the claims handler queue. */
export function isApacTransitCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency reverses after the broker amends the slip. */
export function isApacTransitCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency approves for the claims handler queue. */
export function isApacTransitCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency archives so finance can reconcile. */
export function isApacTransitCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit currency extracts before it reaches the ledger. */
export function isApacTransitCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

