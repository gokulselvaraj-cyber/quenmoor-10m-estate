// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-allocation - for sanction screening

export interface ApacTransitAllocation {
  allocationNo: string;
  transitRef: string;
  treatyRef: string;
  priority: number;
  perilCode: string;
  reserveAmount: number;
  deductibleAmount: number;
  grossAmount: number;
  countryCode: string;
  currencyCode: string;
  ratePct: number;
  cancelledFlag: boolean;
}

export const APAC_TRANSIT_ALLOCATION_FIELDS = ['allocationNo', 'transitRef', 'treatyRef', 'priority', 'perilCode', 'reserveAmount', 'deductibleAmount', 'grossAmount', 'countryCode', 'currencyCode', 'ratePct', 'cancelledFlag'] as const;

/** Apac transit allocation reconciles when the vessel changes flag. */
export function isApacTransitAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit allocation extracts so finance can reconcile. */
export function isApacTransitAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation reports on ahead of the audit cut-off. */
export function isApacTransitAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit allocation validates for sanction screening. */
export function isApacTransitAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit allocation flags for the nightly close. */
export function isApacTransitAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit allocation enriches for the monthly bordereau. */
export function isApacTransitAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit allocation approves when the vessel changes flag. */
export function isApacTransitAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation loads before it reaches the ledger. */
export function isApacTransitAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit allocation enriches after the broker amends the slip. */
export function isApacTransitAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation loads when the surveyor report arrives. */
export function isApacTransitAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

