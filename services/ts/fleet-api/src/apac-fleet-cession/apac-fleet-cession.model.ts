// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cession - for the nightly close

export interface ApacFleetCession {
  cessionNo: string;
  fleetRef: string;
  expiryDate: string;
  portOfLoading: string;
  perilCode: string;
  grossAmount: number;
  createdBy: string;
  settlementDate: string;
  grossWeightKg: number;
}

export const APAC_FLEET_CESSION_FIELDS = ['cessionNo', 'fleetRef', 'expiryDate', 'portOfLoading', 'perilCode', 'grossAmount', 'createdBy', 'settlementDate', 'grossWeightKg'] as const;

/** Apac fleet cession extracts for the claims handler queue. */
export function isApacFleetCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cession screens so finance can reconcile. */
export function isApacFleetCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cession approves after the broker amends the slip. */
export function isApacFleetCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cession reverses for the monthly bordereau. */
export function isApacFleetCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cession posts for sanction screening. */
export function isApacFleetCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cession validates when the vessel changes flag. */
export function isApacFleetCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cession reports on for sanction screening. */
export function isApacFleetCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

