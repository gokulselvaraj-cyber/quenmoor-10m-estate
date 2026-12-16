// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-currency - for the claims handler queue

export interface InlandCurrency {
  currencyNo: string;
  inlandRef: string;
  effectiveDate: string;
  currencyCode: string;
  ratePct: number;
  contactEmail: string;
  taxAmount: number;
  createdTs?: string;
  surveyorRef: string;
  grossWeightKg: number;
}

export const INLAND_CURRENCY_FIELDS = ['currencyNo', 'inlandRef', 'effectiveDate', 'currencyCode', 'ratePct', 'contactEmail', 'taxAmount', 'createdTs', 'surveyorRef', 'grossWeightKg'] as const;

/** Inland currency validates before it reaches the ledger. */
export function isInlandCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency archives for sanction screening. */
export function isInlandCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency flags so finance can reconcile. */
export function isInlandCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency archives when the vessel changes flag. */
export function isInlandCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

