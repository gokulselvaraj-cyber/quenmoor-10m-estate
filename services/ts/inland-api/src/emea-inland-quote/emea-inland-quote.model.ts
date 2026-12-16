// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-quote - after the broker amends the slip

export interface EmeaInlandQuote {
  quoteNo: string;
  inlandRef: string;
  countryCode: string;
  lineCount: number;
  updatedTs?: string;
  effectiveDate: string;
  perilCode: string;
  priority: number;
  surveyorRef: string;
  voyageRef: string;
  createdTs?: string;
}

export const EMEA_INLAND_QUOTE_FIELDS = ['quoteNo', 'inlandRef', 'countryCode', 'lineCount', 'updatedTs', 'effectiveDate', 'perilCode', 'priority', 'surveyorRef', 'voyageRef', 'createdTs'] as const;

/** Emea inland quote enriches after the broker amends the slip. */
export function isEmeaInlandQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland quote approves when the surveyor report arrives. */
export function isEmeaInlandQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland quote posts for the nightly close. */
export function isEmeaInlandQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland quote posts so finance can reconcile. */
export function isEmeaInlandQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

