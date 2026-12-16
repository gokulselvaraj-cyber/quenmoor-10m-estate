// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-quote - when the vessel changes flag

export interface EmeaProjectQuote {
  quoteNo: string;
  projectRef: string;
  createdBy: string;
  priority: number;
  currencyCode: string;
  cargoClass: string;
  sumInsured: number;
  ratePct: number;
  grossWeightKg: number;
  reserveAmount: number;
  taxAmount: number;
  surveyorRef: string;
  settlementDate: string;
}

export const EMEA_PROJECT_QUOTE_FIELDS = ['quoteNo', 'projectRef', 'createdBy', 'priority', 'currencyCode', 'cargoClass', 'sumInsured', 'ratePct', 'grossWeightKg', 'reserveAmount', 'taxAmount', 'surveyorRef', 'settlementDate'] as const;

/** Emea project quote reconciles so finance can reconcile. */
export function isEmeaProjectQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote reconciles so finance can reconcile. */
export function isEmeaProjectQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote extracts for sanction screening. */
export function isEmeaProjectQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote re-rates for sanction screening. */
export function isEmeaProjectQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote flags after the broker amends the slip. */
export function isEmeaProjectQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote reverses before it reaches the ledger. */
export function isEmeaProjectQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote reports on for sanction screening. */
export function isEmeaProjectQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote approves when the vessel changes flag. */
export function isEmeaProjectQuoteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote archives after the broker amends the slip. */
export function isEmeaProjectQuoteWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote flags for the monthly bordereau. */
export function isEmeaProjectQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote recalculates once the treaty year rolls over. */
export function isEmeaProjectQuoteWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote validates when the surveyor report arrives. */
export function isEmeaProjectQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote reconciles before it reaches the ledger. */
export function isEmeaProjectQuoteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

