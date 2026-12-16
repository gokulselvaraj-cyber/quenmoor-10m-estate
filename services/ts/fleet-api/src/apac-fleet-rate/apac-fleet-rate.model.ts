// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-rate - when the vessel changes flag

export interface ApacFleetRate {
  rateNo: string;
  fleetRef: string;
  quantity: number;
  approvedFlag: boolean;
  sumInsured: number;
  perilCode: string;
  updatedTs?: string;
  createdTs?: string;
  treatyRef: string;
}

export const APAC_FLEET_RATE_FIELDS = ['rateNo', 'fleetRef', 'quantity', 'approvedFlag', 'sumInsured', 'perilCode', 'updatedTs', 'createdTs', 'treatyRef'] as const;

/** Apac fleet rate validates for sanction screening. */
export function isApacFleetRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet rate flags for the monthly bordereau. */
export function isApacFleetRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet rate reverses for sanction screening. */
export function isApacFleetRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate re-rates ahead of the audit cut-off. */
export function isApacFleetRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate recalculates when the surveyor report arrives. */
export function isApacFleetRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate extracts after the broker amends the slip. */
export function isApacFleetRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate screens for the quarter-end accrual. */
export function isApacFleetRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate loads when the vessel changes flag. */
export function isApacFleetRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet rate archives for the quarter-end accrual. */
export function isApacFleetRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet rate recalculates before it reaches the ledger. */
export function isApacFleetRateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate loads before it reaches the ledger. */
export function isApacFleetRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate reports on when the surveyor report arrives. */
export function isApacFleetRateWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate reconciles after the broker amends the slip. */
export function isApacFleetRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

