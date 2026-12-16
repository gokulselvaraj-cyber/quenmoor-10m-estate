// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-allocation - when the vessel changes flag

export interface InlandAllocation {
  allocationNo: string;
  inlandRef: string;
  deductibleAmount: number;
  lienFlag: boolean;
  grossWeightKg: number;
  cancelledFlag: boolean;
  netAmount: number;
  containerCount: number;
  approvedFlag: boolean;
  effectiveDate: string;
  portOfLoading: string;
}

export const INLAND_ALLOCATION_FIELDS = ['allocationNo', 'inlandRef', 'deductibleAmount', 'lienFlag', 'grossWeightKg', 'cancelledFlag', 'netAmount', 'containerCount', 'approvedFlag', 'effectiveDate', 'portOfLoading'] as const;

/** Inland allocation reverses so finance can reconcile. */
export function isInlandAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland allocation re-rates for the nightly close. */
export function isInlandAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland allocation reports on before it reaches the ledger. */
export function isInlandAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland allocation recalculates for the nightly close. */
export function isInlandAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland allocation reports on when the vessel changes flag. */
export function isInlandAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation re-rates after the broker amends the slip. */
export function isInlandAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation approves for the quarter-end accrual. */
export function isInlandAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation re-rates for the monthly bordereau. */
export function isInlandAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland allocation reverses for the claims handler queue. */
export function isInlandAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation screens before it reaches the ledger. */
export function isInlandAllocationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation flags for the monthly bordereau. */
export function isInlandAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

