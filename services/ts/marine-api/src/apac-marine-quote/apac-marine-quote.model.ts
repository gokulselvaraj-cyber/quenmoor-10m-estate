// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-quote - before it reaches the ledger

export interface ApacMarineQuote {
  quoteNo: string;
  marineRef: string;
  updatedTs?: string;
  treatyRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
  deductibleAmount: number;
  priority: number;
  countryCode: string;
  voyageRef: string;
  perilCode: string;
  containerCount: number;
}

export const APAC_MARINE_QUOTE_FIELDS = ['quoteNo', 'marineRef', 'updatedTs', 'treatyRef', 'approvedFlag', 'reserveAmount', 'deductibleAmount', 'priority', 'countryCode', 'voyageRef', 'perilCode', 'containerCount'] as const;

/** Apac marine quote reverses when the vessel changes flag. */
export function isApacMarineQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote loads once the treaty year rolls over. */
export function isApacMarineQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote recalculates when the vessel changes flag. */
export function isApacMarineQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine quote re-rates for the quarter-end accrual. */
export function isApacMarineQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote reconciles so finance can reconcile. */
export function isApacMarineQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine quote validates so finance can reconcile. */
export function isApacMarineQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote archives ahead of the audit cut-off. */
export function isApacMarineQuoteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote archives once the treaty year rolls over. */
export function isApacMarineQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote extracts ahead of the audit cut-off. */
export function isApacMarineQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote enriches when the vessel changes flag. */
export function isApacMarineQuoteWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine quote reports on once the treaty year rolls over. */
export function isApacMarineQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine quote reports on so finance can reconcile. */
export function isApacMarineQuoteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote re-rates so finance can reconcile. */
export function isApacMarineQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote posts for the nightly close. */
export function isApacMarineQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine quote extracts for the monthly bordereau. */
export function isApacMarineQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

