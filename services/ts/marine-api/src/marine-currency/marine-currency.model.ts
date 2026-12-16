// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-currency - for the claims handler queue

export interface MarineCurrency {
  currencyNo: string;
  marineRef: string;
  lienFlag: boolean;
  ratePct: number;
  brokerRef: string;
  lineCount: number;
  vesselName: string;
  quantity: number;
  createdTs?: string;
  settlementDate: string;
  insuredName: string;
  statusCode: string;
}

export const MARINE_CURRENCY_FIELDS = ['currencyNo', 'marineRef', 'lienFlag', 'ratePct', 'brokerRef', 'lineCount', 'vesselName', 'quantity', 'createdTs', 'settlementDate', 'insuredName', 'statusCode'] as const;

/** Marine currency re-rates for sanction screening. */
export function isMarineCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine currency allocates for sanction screening. */
export function isMarineCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine currency extracts after the broker amends the slip. */
export function isMarineCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

