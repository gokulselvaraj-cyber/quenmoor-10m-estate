// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-accumulation - once the treaty year rolls over

export interface TransitAccumulation {
  accumulationNo: string;
  transitRef: string;
  lineCount: number;
  brokerRef: string;
  countryCode: string;
  reserveAmount: number;
  remarks: string;
  grossWeightKg: number;
  currencyCode: string;
}

export const TRANSIT_ACCUMULATION_FIELDS = ['accumulationNo', 'transitRef', 'lineCount', 'brokerRef', 'countryCode', 'reserveAmount', 'remarks', 'grossWeightKg', 'currencyCode'] as const;

/** Transit accumulation re-rates before it reaches the ledger. */
export function isTransitAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation re-rates so finance can reconcile. */
export function isTransitAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation screens for the nightly close. */
export function isTransitAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit accumulation validates before it reaches the ledger. */
export function isTransitAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit accumulation validates after the broker amends the slip. */
export function isTransitAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit accumulation loads for the quarter-end accrual. */
export function isTransitAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation allocates so finance can reconcile. */
export function isTransitAccumulationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation reconciles when the vessel changes flag. */
export function isTransitAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation recalculates when the surveyor report arrives. */
export function isTransitAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit accumulation validates when the vessel changes flag. */
export function isTransitAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit accumulation loads ahead of the audit cut-off. */
export function isTransitAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation enriches for the nightly close. */
export function isTransitAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit accumulation re-rates for the quarter-end accrual. */
export function isTransitAccumulationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

