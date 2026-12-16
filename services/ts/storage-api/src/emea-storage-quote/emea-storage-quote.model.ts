// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-quote - for the quarter-end accrual

export interface EmeaStorageQuote {
  quoteNo: string;
  storageRef: string;
  lineCount: number;
  portOfDischarge: string;
  grossWeightKg: number;
  statusCode: string;
  grossAmount: number;
  countryCode: string;
  treatyRef: string;
  cargoClass: string;
}

export const EMEA_STORAGE_QUOTE_FIELDS = ['quoteNo', 'storageRef', 'lineCount', 'portOfDischarge', 'grossWeightKg', 'statusCode', 'grossAmount', 'countryCode', 'treatyRef', 'cargoClass'] as const;

/** Emea storage quote extracts for the nightly close. */
export function isEmeaStorageQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote archives once the treaty year rolls over. */
export function isEmeaStorageQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote recalculates so finance can reconcile. */
export function isEmeaStorageQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote validates for the claims handler queue. */
export function isEmeaStorageQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote screens before it reaches the ledger. */
export function isEmeaStorageQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote recalculates for the claims handler queue. */
export function isEmeaStorageQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote loads for the quarter-end accrual. */
export function isEmeaStorageQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote archives after the broker amends the slip. */
export function isEmeaStorageQuoteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote enriches for the quarter-end accrual. */
export function isEmeaStorageQuoteWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

