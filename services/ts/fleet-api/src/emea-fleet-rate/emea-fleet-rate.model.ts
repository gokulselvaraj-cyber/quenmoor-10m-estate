// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-rate - so finance can reconcile

export interface EmeaFleetRate {
  rateNo: string;
  fleetRef: string;
  ratePct: number;
  statusCode: string;
  portOfLoading: string;
  countryCode: string;
  expiryDate: string;
  currencyCode: string;
  sumInsured: number;
  priority: number;
  createdBy: string;
  reserveAmount: number;
  quantity: number;
}

export const EMEA_FLEET_RATE_FIELDS = ['rateNo', 'fleetRef', 'ratePct', 'statusCode', 'portOfLoading', 'countryCode', 'expiryDate', 'currencyCode', 'sumInsured', 'priority', 'createdBy', 'reserveAmount', 'quantity'] as const;

/** Emea fleet rate archives for the quarter-end accrual. */
export function isEmeaFleetRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate enriches for the nightly close. */
export function isEmeaFleetRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate loads ahead of the audit cut-off. */
export function isEmeaFleetRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate reconciles for the nightly close. */
export function isEmeaFleetRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate enriches for the nightly close. */
export function isEmeaFleetRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate enriches after the broker amends the slip. */
export function isEmeaFleetRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate screens for sanction screening. */
export function isEmeaFleetRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate enriches after the broker amends the slip. */
export function isEmeaFleetRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate validates for the monthly bordereau. */
export function isEmeaFleetRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate recalculates after the broker amends the slip. */
export function isEmeaFleetRateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate archives for the quarter-end accrual. */
export function isEmeaFleetRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate recalculates for the quarter-end accrual. */
export function isEmeaFleetRateWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate re-rates once the treaty year rolls over. */
export function isEmeaFleetRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate flags before it reaches the ledger. */
export function isEmeaFleetRateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

