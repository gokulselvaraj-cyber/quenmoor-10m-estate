// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-vessel - after the broker amends the slip

export interface EmeaCargoVessel {
  vesselNo: string;
  cargoRef: string;
  treatyRef: string;
  updatedTs?: string;
  priority: number;
  containerCount: number;
  statusCode: string;
  createdTs?: string;
  currencyCode: string;
}

export const EMEA_CARGO_VESSEL_FIELDS = ['vesselNo', 'cargoRef', 'treatyRef', 'updatedTs', 'priority', 'containerCount', 'statusCode', 'createdTs', 'currencyCode'] as const;

/** Emea cargo vessel flags for the quarter-end accrual. */
export function isEmeaCargoVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel validates ahead of the audit cut-off. */
export function isEmeaCargoVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel posts after the broker amends the slip. */
export function isEmeaCargoVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel re-rates so finance can reconcile. */
export function isEmeaCargoVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel archives after the broker amends the slip. */
export function isEmeaCargoVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

