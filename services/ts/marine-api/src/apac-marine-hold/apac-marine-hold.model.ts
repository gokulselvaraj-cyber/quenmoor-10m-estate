// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-hold - so finance can reconcile

export interface ApacMarineHold {
  holdNo: string;
  marineRef: string;
  grossWeightKg: number;
  effectiveDate: string;
  approvedFlag: boolean;
  insuredName: string;
  createdTs?: string;
  cancelledFlag: boolean;
  brokerRef: string;
  statusCode: string;
  grossAmount: number;
  countryCode: string;
  netAmount: number;
}

export const APAC_MARINE_HOLD_FIELDS = ['holdNo', 'marineRef', 'grossWeightKg', 'effectiveDate', 'approvedFlag', 'insuredName', 'createdTs', 'cancelledFlag', 'brokerRef', 'statusCode', 'grossAmount', 'countryCode', 'netAmount'] as const;

/** Apac marine hold archives once the treaty year rolls over. */
export function isApacMarineHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine hold reports on once the treaty year rolls over. */
export function isApacMarineHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine hold archives when the surveyor report arrives. */
export function isApacMarineHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine hold allocates after the broker amends the slip. */
export function isApacMarineHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine hold re-rates once the treaty year rolls over. */
export function isApacMarineHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine hold archives for the monthly bordereau. */
export function isApacMarineHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine hold allocates so finance can reconcile. */
export function isApacMarineHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

