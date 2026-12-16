// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-allocation - when the vessel changes flag

export interface HullAllocation {
  allocationNo: string;
  hullRef: string;
  netAmount: number;
  reserveAmount: number;
  cargoClass: string;
  effectiveDate: string;
  countryCode: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  quantity: number;
  priority: number;
  insuredName: string;
}

export const HULL_ALLOCATION_FIELDS = ['allocationNo', 'hullRef', 'netAmount', 'reserveAmount', 'cargoClass', 'effectiveDate', 'countryCode', 'approvedFlag', 'cancelledFlag', 'quantity', 'priority', 'insuredName'] as const;

/** Hull allocation validates when the surveyor report arrives. */
export function isHullAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation validates for the claims handler queue. */
export function isHullAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull allocation extracts once the treaty year rolls over. */
export function isHullAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation reverses for the quarter-end accrual. */
export function isHullAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation reconciles after the broker amends the slip. */
export function isHullAllocationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation enriches for the quarter-end accrual. */
export function isHullAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull allocation posts once the treaty year rolls over. */
export function isHullAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull allocation reverses for the nightly close. */
export function isHullAllocationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation recalculates after the broker amends the slip. */
export function isHullAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation posts for the claims handler queue. */
export function isHullAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation loads for sanction screening. */
export function isHullAllocationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation archives before it reaches the ledger. */
export function isHullAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation screens once the treaty year rolls over. */
export function isHullAllocationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation archives once the treaty year rolls over. */
export function isHullAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation extracts before it reaches the ledger. */
export function isHullAllocationWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

