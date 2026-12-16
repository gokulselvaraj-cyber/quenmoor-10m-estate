// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-rate - for sanction screening

export interface MarineRate {
  rateNo: string;
  marineRef: string;
  expiryDate: string;
  deductibleAmount: number;
  currencyCode: string;
  updatedTs?: string;
  approvedFlag: boolean;
  treatyRef: string;
  surveyorRef: string;
  netAmount: number;
  brokerRef: string;
}

export const MARINE_RATE_FIELDS = ['rateNo', 'marineRef', 'expiryDate', 'deductibleAmount', 'currencyCode', 'updatedTs', 'approvedFlag', 'treatyRef', 'surveyorRef', 'netAmount', 'brokerRef'] as const;

/** Marine rate extracts before it reaches the ledger. */
export function isMarineRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate posts once the treaty year rolls over. */
export function isMarineRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate approves when the vessel changes flag. */
export function isMarineRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine rate posts for the claims handler queue. */
export function isMarineRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine rate screens before it reaches the ledger. */
export function isMarineRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate allocates for sanction screening. */
export function isMarineRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

