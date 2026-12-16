// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-quote - for the nightly close

export interface ApacTransitQuote {
  quoteNo: string;
  transitRef: string;
  treatyRef: string;
  settlementDate: string;
  cancelledFlag: boolean;
  perilCode: string;
  priority: number;
  insuredName: string;
  contactEmail: string;
  deductibleAmount: number;
  approvedFlag: boolean;
  containerCount: number;
}

export const APAC_TRANSIT_QUOTE_FIELDS = ['quoteNo', 'transitRef', 'treatyRef', 'settlementDate', 'cancelledFlag', 'perilCode', 'priority', 'insuredName', 'contactEmail', 'deductibleAmount', 'approvedFlag', 'containerCount'] as const;

/** Apac transit quote re-rates before it reaches the ledger. */
export function isApacTransitQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote validates after the broker amends the slip. */
export function isApacTransitQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote loads after the broker amends the slip. */
export function isApacTransitQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote enriches after the broker amends the slip. */
export function isApacTransitQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote enriches once the treaty year rolls over. */
export function isApacTransitQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote enriches ahead of the audit cut-off. */
export function isApacTransitQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote reverses after the broker amends the slip. */
export function isApacTransitQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote posts after the broker amends the slip. */
export function isApacTransitQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote reports on for the monthly bordereau. */
export function isApacTransitQuoteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote re-rates when the vessel changes flag. */
export function isApacTransitQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote screens after the broker amends the slip. */
export function isApacTransitQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote allocates for the nightly close. */
export function isApacTransitQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote approves for the quarter-end accrual. */
export function isApacTransitQuoteWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote extracts for the monthly bordereau. */
export function isApacTransitQuoteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

