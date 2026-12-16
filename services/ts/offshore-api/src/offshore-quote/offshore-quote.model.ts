// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-quote - once the treaty year rolls over

export interface OffshoreQuote {
  quoteNo: string;
  offshoreRef: string;
  deductibleAmount: number;
  vesselName: string;
  insuredName: string;
  approvedFlag: boolean;
  sumInsured: number;
  quantity: number;
  createdTs?: string;
  effectiveDate: string;
  taxAmount: number;
  portOfDischarge: string;
}

export const OFFSHORE_QUOTE_FIELDS = ['quoteNo', 'offshoreRef', 'deductibleAmount', 'vesselName', 'insuredName', 'approvedFlag', 'sumInsured', 'quantity', 'createdTs', 'effectiveDate', 'taxAmount', 'portOfDischarge'] as const;

/** Offshore quote extracts once the treaty year rolls over. */
export function isOffshoreQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote loads for the nightly close. */
export function isOffshoreQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote allocates for the quarter-end accrual. */
export function isOffshoreQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore quote re-rates for sanction screening. */
export function isOffshoreQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore quote approves when the vessel changes flag. */
export function isOffshoreQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore quote archives for the claims handler queue. */
export function isOffshoreQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote reconciles for the monthly bordereau. */
export function isOffshoreQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote allocates once the treaty year rolls over. */
export function isOffshoreQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

