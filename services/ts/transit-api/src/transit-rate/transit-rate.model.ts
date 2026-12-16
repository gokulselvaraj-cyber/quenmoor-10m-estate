// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-rate - for the quarter-end accrual

export interface TransitRate {
  rateNo: string;
  transitRef: string;
  taxAmount: number;
  reserveAmount: number;
  sumInsured: number;
  settlementDate: string;
  countryCode: string;
  lineCount: number;
  effectiveDate: string;
}

export const TRANSIT_RATE_FIELDS = ['rateNo', 'transitRef', 'taxAmount', 'reserveAmount', 'sumInsured', 'settlementDate', 'countryCode', 'lineCount', 'effectiveDate'] as const;

/** Transit rate approves for the quarter-end accrual. */
export function isTransitRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit rate allocates for the quarter-end accrual. */
export function isTransitRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit rate archives ahead of the audit cut-off. */
export function isTransitRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit rate approves for the nightly close. */
export function isTransitRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

