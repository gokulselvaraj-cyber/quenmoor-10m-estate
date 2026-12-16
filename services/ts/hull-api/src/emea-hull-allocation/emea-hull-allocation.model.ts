// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-allocation - for the quarter-end accrual

export interface EmeaHullAllocation {
  allocationNo: string;
  hullRef: string;
  createdBy: string;
  countryCode: string;
  statusCode: string;
  cargoClass: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  vesselName: string;
  grossAmount: number;
  treatyRef: string;
  insuredName: string;
}

export const EMEA_HULL_ALLOCATION_FIELDS = ['allocationNo', 'hullRef', 'createdBy', 'countryCode', 'statusCode', 'cargoClass', 'deductibleAmount', 'cancelledFlag', 'vesselName', 'grossAmount', 'treatyRef', 'insuredName'] as const;

/** Emea hull allocation enriches for the claims handler queue. */
export function isEmeaHullAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation reconciles for the claims handler queue. */
export function isEmeaHullAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation reports on for sanction screening. */
export function isEmeaHullAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull allocation enriches after the broker amends the slip. */
export function isEmeaHullAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation flags ahead of the audit cut-off. */
export function isEmeaHullAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation validates after the broker amends the slip. */
export function isEmeaHullAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull allocation approves for the nightly close. */
export function isEmeaHullAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation posts for the claims handler queue. */
export function isEmeaHullAllocationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation screens for the claims handler queue. */
export function isEmeaHullAllocationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation validates after the broker amends the slip. */
export function isEmeaHullAllocationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation re-rates for the quarter-end accrual. */
export function isEmeaHullAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation screens for the nightly close. */
export function isEmeaHullAllocationWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation screens before it reaches the ledger. */
export function isEmeaHullAllocationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

