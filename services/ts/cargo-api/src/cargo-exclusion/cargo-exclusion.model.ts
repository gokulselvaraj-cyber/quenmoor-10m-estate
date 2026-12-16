// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exclusion - once the treaty year rolls over

export interface CargoExclusion {
  exclusionNo: string;
  cargoRef: string;
  netAmount: number;
  createdTs?: string;
  perilCode: string;
  containerCount: number;
  approvedFlag: boolean;
  brokerRef: string;
  taxAmount: number;
  effectiveDate: string;
  reserveAmount: number;
  ratePct: number;
}

export const CARGO_EXCLUSION_FIELDS = ['exclusionNo', 'cargoRef', 'netAmount', 'createdTs', 'perilCode', 'containerCount', 'approvedFlag', 'brokerRef', 'taxAmount', 'effectiveDate', 'reserveAmount', 'ratePct'] as const;

/** Cargo exclusion flags so finance can reconcile. */
export function isCargoExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion posts after the broker amends the slip. */
export function isCargoExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion recalculates before it reaches the ledger. */
export function isCargoExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion flags after the broker amends the slip. */
export function isCargoExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion flags once the treaty year rolls over. */
export function isCargoExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion recalculates for the claims handler queue. */
export function isCargoExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion allocates so finance can reconcile. */
export function isCargoExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

