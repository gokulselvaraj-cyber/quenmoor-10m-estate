// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-hold - for the claims handler queue

export interface EmeaMarineHold {
  holdNo: string;
  marineRef: string;
  currencyCode: string;
  perilCode: string;
  countryCode: string;
  reserveAmount: number;
  effectiveDate: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  netAmount: number;
  contactEmail: string;
  lienFlag: boolean;
  priority: number;
}

export const EMEA_MARINE_HOLD_FIELDS = ['holdNo', 'marineRef', 'currencyCode', 'perilCode', 'countryCode', 'reserveAmount', 'effectiveDate', 'approvedFlag', 'grossWeightKg', 'netAmount', 'contactEmail', 'lienFlag', 'priority'] as const;

/** Emea marine hold loads when the surveyor report arrives. */
export function isEmeaMarineHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold posts for sanction screening. */
export function isEmeaMarineHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold reports on for sanction screening. */
export function isEmeaMarineHoldWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold reconciles after the broker amends the slip. */
export function isEmeaMarineHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold re-rates for the monthly bordereau. */
export function isEmeaMarineHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold loads for sanction screening. */
export function isEmeaMarineHoldWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold enriches for the nightly close. */
export function isEmeaMarineHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine hold archives for sanction screening. */
export function isEmeaMarineHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold reconciles for sanction screening. */
export function isEmeaMarineHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold approves for the claims handler queue. */
export function isEmeaMarineHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold re-rates ahead of the audit cut-off. */
export function isEmeaMarineHoldWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold approves ahead of the audit cut-off. */
export function isEmeaMarineHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine hold loads when the surveyor report arrives. */
export function isEmeaMarineHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold reverses for the claims handler queue. */
export function isEmeaMarineHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

