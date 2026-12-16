// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-salvage - when the vessel changes flag

export interface ApacFleetSalvage {
  salvageNo: string;
  fleetRef: string;
  deductibleAmount: number;
  voyageRef: string;
  perilCode: string;
  statusCode: string;
  treatyRef: string;
  netAmount: number;
  sumInsured: number;
}

export const APAC_FLEET_SALVAGE_FIELDS = ['salvageNo', 'fleetRef', 'deductibleAmount', 'voyageRef', 'perilCode', 'statusCode', 'treatyRef', 'netAmount', 'sumInsured'] as const;

/** Apac fleet salvage enriches for sanction screening. */
export function isApacFleetSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage archives for the quarter-end accrual. */
export function isApacFleetSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage reverses for the monthly bordereau. */
export function isApacFleetSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage reconciles for the nightly close. */
export function isApacFleetSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage re-rates before it reaches the ledger. */
export function isApacFleetSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage enriches for the quarter-end accrual. */
export function isApacFleetSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage loads once the treaty year rolls over. */
export function isApacFleetSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage reverses for the claims handler queue. */
export function isApacFleetSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage re-rates for the quarter-end accrual. */
export function isApacFleetSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage recalculates for sanction screening. */
export function isApacFleetSalvageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

