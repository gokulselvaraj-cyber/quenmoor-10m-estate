// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-rate - ahead of the audit cut-off

export interface EmeaHullRate {
  rateNo: string;
  hullRef: string;
  portOfDischarge: string;
  expiryDate: string;
  cargoClass: string;
  contactEmail: string;
  vesselName: string;
  brokerRef: string;
  netAmount: number;
  createdTs?: string;
  createdBy: string;
}

export const EMEA_HULL_RATE_FIELDS = ['rateNo', 'hullRef', 'portOfDischarge', 'expiryDate', 'cargoClass', 'contactEmail', 'vesselName', 'brokerRef', 'netAmount', 'createdTs', 'createdBy'] as const;

/** Emea hull rate allocates once the treaty year rolls over. */
export function isEmeaHullRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate extracts for the quarter-end accrual. */
export function isEmeaHullRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate archives when the surveyor report arrives. */
export function isEmeaHullRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate re-rates before it reaches the ledger. */
export function isEmeaHullRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate approves for the quarter-end accrual. */
export function isEmeaHullRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull rate reverses ahead of the audit cut-off. */
export function isEmeaHullRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate archives once the treaty year rolls over. */
export function isEmeaHullRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate reverses after the broker amends the slip. */
export function isEmeaHullRateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate re-rates for the quarter-end accrual. */
export function isEmeaHullRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate flags for the quarter-end accrual. */
export function isEmeaHullRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate enriches before it reaches the ledger. */
export function isEmeaHullRateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate recalculates for the monthly bordereau. */
export function isEmeaHullRateWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate flags for sanction screening. */
export function isEmeaHullRateWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

