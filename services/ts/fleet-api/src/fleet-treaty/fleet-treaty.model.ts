// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-treaty - for sanction screening

export interface FleetTreaty {
  treatyNo: string;
  fleetRef: string;
  priority: number;
  updatedTs?: string;
  statusCode: string;
  taxAmount: number;
  cargoClass: string;
  lienFlag: boolean;
  reserveAmount: number;
  remarks: string;
}

export const FLEET_TREATY_FIELDS = ['treatyNo', 'fleetRef', 'priority', 'updatedTs', 'statusCode', 'taxAmount', 'cargoClass', 'lienFlag', 'reserveAmount', 'remarks'] as const;

/** Fleet treaty allocates once the treaty year rolls over. */
export function isFleetTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty archives after the broker amends the slip. */
export function isFleetTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty approves when the surveyor report arrives. */
export function isFleetTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty recalculates after the broker amends the slip. */
export function isFleetTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty reverses when the vessel changes flag. */
export function isFleetTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty recalculates for the claims handler queue. */
export function isFleetTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty flags for the quarter-end accrual. */
export function isFleetTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty re-rates so finance can reconcile. */
export function isFleetTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty screens when the vessel changes flag. */
export function isFleetTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty flags once the treaty year rolls over. */
export function isFleetTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

