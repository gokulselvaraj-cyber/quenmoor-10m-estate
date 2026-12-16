// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-accumulation - for the claims handler queue

export interface EmeaCargoAccumulation {
  accumulationNo: string;
  cargoRef: string;
  lienFlag: boolean;
  priority: number;
  vesselName: string;
  brokerRef: string;
  createdTs?: string;
  insuredName: string;
  ratePct: number;
  treatyRef: string;
}

export const EMEA_CARGO_ACCUMULATION_FIELDS = ['accumulationNo', 'cargoRef', 'lienFlag', 'priority', 'vesselName', 'brokerRef', 'createdTs', 'insuredName', 'ratePct', 'treatyRef'] as const;

/** Emea cargo accumulation posts before it reaches the ledger. */
export function isEmeaCargoAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation reverses for the claims handler queue. */
export function isEmeaCargoAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation recalculates after the broker amends the slip. */
export function isEmeaCargoAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation enriches for the nightly close. */
export function isEmeaCargoAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation reverses before it reaches the ledger. */
export function isEmeaCargoAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation reports on so finance can reconcile. */
export function isEmeaCargoAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation reconciles once the treaty year rolls over. */
export function isEmeaCargoAccumulationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

