// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-quote - for the monthly bordereau

export interface ApacLiabilityQuote {
  quoteNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  sumInsured: number;
  surveyorRef: string;
  effectiveDate: string;
  treatyRef: string;
  settlementDate: string;
  reserveAmount: number;
}

export const APAC_LIABILITY_QUOTE_FIELDS = ['quoteNo', 'liabilityRef', 'portOfDischarge', 'sumInsured', 'surveyorRef', 'effectiveDate', 'treatyRef', 'settlementDate', 'reserveAmount'] as const;

/** Apac liability quote flags so finance can reconcile. */
export function isApacLiabilityQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote reports on once the treaty year rolls over. */
export function isApacLiabilityQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability quote allocates after the broker amends the slip. */
export function isApacLiabilityQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote reverses after the broker amends the slip. */
export function isApacLiabilityQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote screens once the treaty year rolls over. */
export function isApacLiabilityQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote recalculates before it reaches the ledger. */
export function isApacLiabilityQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote posts when the vessel changes flag. */
export function isApacLiabilityQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote validates before it reaches the ledger. */
export function isApacLiabilityQuoteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote re-rates for sanction screening. */
export function isApacLiabilityQuoteWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote flags when the surveyor report arrives. */
export function isApacLiabilityQuoteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

