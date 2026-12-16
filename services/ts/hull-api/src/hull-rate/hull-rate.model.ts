// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-rate - ahead of the audit cut-off

export interface HullRate {
  rateNo: string;
  hullRef: string;
  treatyRef: string;
  countryCode: string;
  updatedTs?: string;
  effectiveDate: string;
  vesselName: string;
  grossWeightKg: number;
  portOfLoading: string;
}

export const HULL_RATE_FIELDS = ['rateNo', 'hullRef', 'treatyRef', 'countryCode', 'updatedTs', 'effectiveDate', 'vesselName', 'grossWeightKg', 'portOfLoading'] as const;

/** Hull rate reconciles once the treaty year rolls over. */
export function isHullRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull rate recalculates for the quarter-end accrual. */
export function isHullRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull rate recalculates for the claims handler queue. */
export function isHullRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

