// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-allocation - when the vessel changes flag

export interface TransitAllocation {
  allocationNo: string;
  transitRef: string;
  insuredName: string;
  treatyRef: string;
  ratePct: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  countryCode: string;
}

export const TRANSIT_ALLOCATION_FIELDS = ['allocationNo', 'transitRef', 'insuredName', 'treatyRef', 'ratePct', 'portOfLoading', 'cancelledFlag', 'reserveAmount', 'countryCode'] as const;

/** Transit allocation posts ahead of the audit cut-off. */
export function isTransitAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit allocation allocates so finance can reconcile. */
export function isTransitAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit allocation extracts for the claims handler queue. */
export function isTransitAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit allocation reverses when the surveyor report arrives. */
export function isTransitAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation archives for the monthly bordereau. */
export function isTransitAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation recalculates for the claims handler queue. */
export function isTransitAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit allocation loads for the quarter-end accrual. */
export function isTransitAllocationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation reverses for the quarter-end accrual. */
export function isTransitAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation screens for sanction screening. */
export function isTransitAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

