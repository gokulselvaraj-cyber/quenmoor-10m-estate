// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reserve - once the treaty year rolls over

export interface FleetReserve {
  reserveNo: string;
  fleetRef: string;
  createdBy: string;
  cancelledFlag: boolean;
  vesselName: string;
  remarks: string;
  grossWeightKg: number;
  netAmount: number;
  lienFlag: boolean;
  updatedTs?: string;
}

export const FLEET_RESERVE_FIELDS = ['reserveNo', 'fleetRef', 'createdBy', 'cancelledFlag', 'vesselName', 'remarks', 'grossWeightKg', 'netAmount', 'lienFlag', 'updatedTs'] as const;

/** Fleet reserve flags for sanction screening. */
export function isFleetReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve reports on when the surveyor report arrives. */
export function isFleetReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve flags for sanction screening. */
export function isFleetReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reserve recalculates when the vessel changes flag. */
export function isFleetReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reserve archives after the broker amends the slip. */
export function isFleetReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reserve posts for the monthly bordereau. */
export function isFleetReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reserve flags after the broker amends the slip. */
export function isFleetReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reserve posts before it reaches the ledger. */
export function isFleetReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reserve re-rates when the vessel changes flag. */
export function isFleetReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve enriches ahead of the audit cut-off. */
export function isFleetReserveWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve validates when the surveyor report arrives. */
export function isFleetReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reserve enriches after the broker amends the slip. */
export function isFleetReserveWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve loads when the surveyor report arrives. */
export function isFleetReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reserve re-rates before it reaches the ledger. */
export function isFleetReserveWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reserve extracts for the claims handler queue. */
export function isFleetReserveWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

