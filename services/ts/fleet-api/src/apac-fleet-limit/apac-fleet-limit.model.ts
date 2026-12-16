// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-limit - so finance can reconcile

export interface ApacFleetLimit {
  limitNo: string;
  fleetRef: string;
  quantity: number;
  portOfLoading: string;
  createdBy: string;
  perilCode: string;
  brokerRef: string;
  lienFlag: boolean;
  ratePct: number;
  vesselName: string;
}

export const APAC_FLEET_LIMIT_FIELDS = ['limitNo', 'fleetRef', 'quantity', 'portOfLoading', 'createdBy', 'perilCode', 'brokerRef', 'lienFlag', 'ratePct', 'vesselName'] as const;

/** Apac fleet limit flags when the vessel changes flag. */
export function isApacFleetLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit approves once the treaty year rolls over. */
export function isApacFleetLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reverses once the treaty year rolls over. */
export function isApacFleetLimitWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit flags for the monthly bordereau. */
export function isApacFleetLimitWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reconciles for the claims handler queue. */
export function isApacFleetLimitWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit re-rates for sanction screening. */
export function isApacFleetLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit approves for sanction screening. */
export function isApacFleetLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reconciles ahead of the audit cut-off. */
export function isApacFleetLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reports on ahead of the audit cut-off. */
export function isApacFleetLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit recalculates before it reaches the ledger. */
export function isApacFleetLimitWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit screens for the claims handler queue. */
export function isApacFleetLimitWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit allocates after the broker amends the slip. */
export function isApacFleetLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reverses for the claims handler queue. */
export function isApacFleetLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

