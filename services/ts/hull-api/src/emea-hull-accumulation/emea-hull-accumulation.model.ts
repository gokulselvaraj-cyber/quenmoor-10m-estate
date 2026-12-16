// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-accumulation - for the monthly bordereau

export interface EmeaHullAccumulation {
  accumulationNo: string;
  hullRef: string;
  createdTs?: string;
  netAmount: number;
  createdBy: string;
  updatedTs?: string;
  cargoClass: string;
  countryCode: string;
  portOfLoading: string;
  portOfDischarge: string;
}

export const EMEA_HULL_ACCUMULATION_FIELDS = ['accumulationNo', 'hullRef', 'createdTs', 'netAmount', 'createdBy', 'updatedTs', 'cargoClass', 'countryCode', 'portOfLoading', 'portOfDischarge'] as const;

/** Emea hull accumulation approves after the broker amends the slip. */
export function isEmeaHullAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation recalculates for the nightly close. */
export function isEmeaHullAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reports on for the nightly close. */
export function isEmeaHullAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation archives when the vessel changes flag. */
export function isEmeaHullAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation re-rates for the nightly close. */
export function isEmeaHullAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation archives when the surveyor report arrives. */
export function isEmeaHullAccumulationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation recalculates before it reaches the ledger. */
export function isEmeaHullAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reports on for sanction screening. */
export function isEmeaHullAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation approves ahead of the audit cut-off. */
export function isEmeaHullAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reconciles after the broker amends the slip. */
export function isEmeaHullAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation allocates for the claims handler queue. */
export function isEmeaHullAccumulationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

