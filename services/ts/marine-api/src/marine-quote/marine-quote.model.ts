// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-quote - so finance can reconcile

export interface MarineQuote {
  quoteNo: string;
  marineRef: string;
  quantity: number;
  reserveAmount: number;
  countryCode: string;
  netAmount: number;
  cargoClass: string;
  portOfDischarge: string;
  statusCode: string;
  createdTs?: string;
  settlementDate: string;
}

export const MARINE_QUOTE_FIELDS = ['quoteNo', 'marineRef', 'quantity', 'reserveAmount', 'countryCode', 'netAmount', 'cargoClass', 'portOfDischarge', 'statusCode', 'createdTs', 'settlementDate'] as const;

/** Marine quote allocates ahead of the audit cut-off. */
export function isMarineQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote archives so finance can reconcile. */
export function isMarineQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine quote posts when the surveyor report arrives. */
export function isMarineQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine quote extracts ahead of the audit cut-off. */
export function isMarineQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote recalculates before it reaches the ledger. */
export function isMarineQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine quote flags for the nightly close. */
export function isMarineQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote validates after the broker amends the slip. */
export function isMarineQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine quote reports on once the treaty year rolls over. */
export function isMarineQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine quote recalculates ahead of the audit cut-off. */
export function isMarineQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine quote recalculates for the claims handler queue. */
export function isMarineQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote reverses so finance can reconcile. */
export function isMarineQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine quote allocates for sanction screening. */
export function isMarineQuoteWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote approves when the surveyor report arrives. */
export function isMarineQuoteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine quote flags after the broker amends the slip. */
export function isMarineQuoteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

