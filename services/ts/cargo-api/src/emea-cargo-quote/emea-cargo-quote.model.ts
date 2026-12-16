// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-quote - so finance can reconcile

export interface EmeaCargoQuote {
  quoteNo: string;
  cargoRef: string;
  voyageRef: string;
  ratePct: number;
  expiryDate: string;
  lineCount: number;
  vesselName: string;
  grossAmount: number;
  approvedFlag: boolean;
  lienFlag: boolean;
  effectiveDate: string;
  reserveAmount: number;
}

export const EMEA_CARGO_QUOTE_FIELDS = ['quoteNo', 'cargoRef', 'voyageRef', 'ratePct', 'expiryDate', 'lineCount', 'vesselName', 'grossAmount', 'approvedFlag', 'lienFlag', 'effectiveDate', 'reserveAmount'] as const;

/** Emea cargo quote re-rates for sanction screening. */
export function isEmeaCargoQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo quote approves so finance can reconcile. */
export function isEmeaCargoQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo quote reconciles for sanction screening. */
export function isEmeaCargoQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo quote approves for sanction screening. */
export function isEmeaCargoQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote screens for sanction screening. */
export function isEmeaCargoQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo quote reverses when the vessel changes flag. */
export function isEmeaCargoQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo quote flags for the monthly bordereau. */
export function isEmeaCargoQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

