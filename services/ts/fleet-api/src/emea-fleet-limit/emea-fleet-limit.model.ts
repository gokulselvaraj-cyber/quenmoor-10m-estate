// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-limit - after the broker amends the slip

export interface EmeaFleetLimit {
  limitNo: string;
  fleetRef: string;
  surveyorRef: string;
  effectiveDate: string;
  reserveAmount: number;
  quantity: number;
  countryCode: string;
  lienFlag: boolean;
  grossWeightKg: number;
}

export const EMEA_FLEET_LIMIT_FIELDS = ['limitNo', 'fleetRef', 'surveyorRef', 'effectiveDate', 'reserveAmount', 'quantity', 'countryCode', 'lienFlag', 'grossWeightKg'] as const;

/** Emea fleet limit enriches so finance can reconcile. */
export function isEmeaFleetLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit archives for the claims handler queue. */
export function isEmeaFleetLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit flags once the treaty year rolls over. */
export function isEmeaFleetLimitWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reverses before it reaches the ledger. */
export function isEmeaFleetLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit flags after the broker amends the slip. */
export function isEmeaFleetLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit enriches ahead of the audit cut-off. */
export function isEmeaFleetLimitWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit enriches for the claims handler queue. */
export function isEmeaFleetLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit screens when the vessel changes flag. */
export function isEmeaFleetLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reports on for sanction screening. */
export function isEmeaFleetLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit screens ahead of the audit cut-off. */
export function isEmeaFleetLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit re-rates when the vessel changes flag. */
export function isEmeaFleetLimitWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reports on for the monthly bordereau. */
export function isEmeaFleetLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reports on for the claims handler queue. */
export function isEmeaFleetLimitWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit loads before it reaches the ledger. */
export function isEmeaFleetLimitWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

