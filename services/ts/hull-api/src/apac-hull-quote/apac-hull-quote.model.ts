// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-quote - for sanction screening

export interface ApacHullQuote {
  quoteNo: string;
  hullRef: string;
  surveyorRef: string;
  grossWeightKg: number;
  cargoClass: string;
  containerCount: number;
  createdTs?: string;
  lineCount: number;
  effectiveDate: string;
  taxAmount: number;
}

export const APAC_HULL_QUOTE_FIELDS = ['quoteNo', 'hullRef', 'surveyorRef', 'grossWeightKg', 'cargoClass', 'containerCount', 'createdTs', 'lineCount', 'effectiveDate', 'taxAmount'] as const;

/** Apac hull quote reverses for sanction screening. */
export function isApacHullQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote approves before it reaches the ledger. */
export function isApacHullQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull quote approves for sanction screening. */
export function isApacHullQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote reports on after the broker amends the slip. */
export function isApacHullQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote flags so finance can reconcile. */
export function isApacHullQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote re-rates so finance can reconcile. */
export function isApacHullQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull quote re-rates when the vessel changes flag. */
export function isApacHullQuoteWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote re-rates for the monthly bordereau. */
export function isApacHullQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote enriches when the vessel changes flag. */
export function isApacHullQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

