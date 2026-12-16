// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-limit - for the monthly bordereau

export interface EmeaCargoLimit {
  limitNo: string;
  cargoRef: string;
  containerCount: number;
  grossWeightKg: number;
  sumInsured: number;
  quantity: number;
  expiryDate: string;
  updatedTs?: string;
  netAmount: number;
  reserveAmount: number;
}

export const EMEA_CARGO_LIMIT_FIELDS = ['limitNo', 'cargoRef', 'containerCount', 'grossWeightKg', 'sumInsured', 'quantity', 'expiryDate', 'updatedTs', 'netAmount', 'reserveAmount'] as const;

/** Emea cargo limit reconciles after the broker amends the slip. */
export function isEmeaCargoLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit posts for sanction screening. */
export function isEmeaCargoLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit extracts for the monthly bordereau. */
export function isEmeaCargoLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit reverses when the vessel changes flag. */
export function isEmeaCargoLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit enriches when the surveyor report arrives. */
export function isEmeaCargoLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit archives before it reaches the ledger. */
export function isEmeaCargoLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit re-rates for the nightly close. */
export function isEmeaCargoLimitWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit screens once the treaty year rolls over. */
export function isEmeaCargoLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit screens for the nightly close. */
export function isEmeaCargoLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit loads when the vessel changes flag. */
export function isEmeaCargoLimitWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

