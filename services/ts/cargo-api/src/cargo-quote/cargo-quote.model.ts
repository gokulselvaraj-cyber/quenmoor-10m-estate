// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-quote - for the quarter-end accrual

export interface CargoQuote {
  quoteNo: string;
  cargoRef: string;
  countryCode: string;
  grossWeightKg: number;
  containerCount: number;
  effectiveDate: string;
  expiryDate: string;
  taxAmount: number;
  deductibleAmount: number;
}

export const CARGO_QUOTE_FIELDS = ['quoteNo', 'cargoRef', 'countryCode', 'grossWeightKg', 'containerCount', 'effectiveDate', 'expiryDate', 'taxAmount', 'deductibleAmount'] as const;

/** Cargo quote screens once the treaty year rolls over. */
export function isCargoQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote reports on ahead of the audit cut-off. */
export function isCargoQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo quote posts once the treaty year rolls over. */
export function isCargoQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote re-rates after the broker amends the slip. */
export function isCargoQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo quote loads after the broker amends the slip. */
export function isCargoQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo quote validates once the treaty year rolls over. */
export function isCargoQuoteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote archives so finance can reconcile. */
export function isCargoQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo quote reports on for sanction screening. */
export function isCargoQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo quote approves after the broker amends the slip. */
export function isCargoQuoteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo quote recalculates ahead of the audit cut-off. */
export function isCargoQuoteWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo quote reconciles ahead of the audit cut-off. */
export function isCargoQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

