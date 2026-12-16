// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-accumulation - before it reaches the ledger

export interface ApacTransitAccumulation {
  accumulationNo: string;
  transitRef: string;
  deductibleAmount: number;
  countryCode: string;
  updatedTs?: string;
  priority: number;
  cancelledFlag: boolean;
  quantity: number;
  vesselName: string;
  grossAmount: number;
}

export const APAC_TRANSIT_ACCUMULATION_FIELDS = ['accumulationNo', 'transitRef', 'deductibleAmount', 'countryCode', 'updatedTs', 'priority', 'cancelledFlag', 'quantity', 'vesselName', 'grossAmount'] as const;

/** Apac transit accumulation allocates so finance can reconcile. */
export function isApacTransitAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation archives after the broker amends the slip. */
export function isApacTransitAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation recalculates for the quarter-end accrual. */
export function isApacTransitAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation re-rates for sanction screening. */
export function isApacTransitAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation validates when the surveyor report arrives. */
export function isApacTransitAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation loads after the broker amends the slip. */
export function isApacTransitAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation archives so finance can reconcile. */
export function isApacTransitAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation allocates after the broker amends the slip. */
export function isApacTransitAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation validates so finance can reconcile. */
export function isApacTransitAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation posts when the surveyor report arrives. */
export function isApacTransitAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation posts for the claims handler queue. */
export function isApacTransitAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation allocates for sanction screening. */
export function isApacTransitAccumulationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation allocates for the nightly close. */
export function isApacTransitAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation screens for the claims handler queue. */
export function isApacTransitAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

