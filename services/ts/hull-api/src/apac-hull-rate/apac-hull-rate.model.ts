// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-rate - for the monthly bordereau

export interface ApacHullRate {
  rateNo: string;
  hullRef: string;
  grossWeightKg: number;
  reserveAmount: number;
  perilCode: string;
  ratePct: number;
  statusCode: string;
  grossAmount: number;
  lineCount: number;
  sumInsured: number;
  brokerRef: string;
}

export const APAC_HULL_RATE_FIELDS = ['rateNo', 'hullRef', 'grossWeightKg', 'reserveAmount', 'perilCode', 'ratePct', 'statusCode', 'grossAmount', 'lineCount', 'sumInsured', 'brokerRef'] as const;

/** Apac hull rate flags ahead of the audit cut-off. */
export function isApacHullRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull rate archives ahead of the audit cut-off. */
export function isApacHullRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull rate loads before it reaches the ledger. */
export function isApacHullRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull rate allocates for the monthly bordereau. */
export function isApacHullRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull rate posts for the quarter-end accrual. */
export function isApacHullRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

