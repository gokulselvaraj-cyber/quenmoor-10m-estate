// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-vessel - for the quarter-end accrual

export interface CargoVessel {
  vesselNo: string;
  cargoRef: string;
  perilCode: string;
  netAmount: number;
  createdTs?: string;
  grossWeightKg: number;
  voyageRef: string;
  portOfLoading: string;
  reserveAmount: number;
  updatedTs?: string;
  ratePct: number;
  approvedFlag: boolean;
  vesselName: string;
}

export const CARGO_VESSEL_FIELDS = ['vesselNo', 'cargoRef', 'perilCode', 'netAmount', 'createdTs', 'grossWeightKg', 'voyageRef', 'portOfLoading', 'reserveAmount', 'updatedTs', 'ratePct', 'approvedFlag', 'vesselName'] as const;

/** Cargo vessel reverses before it reaches the ledger. */
export function isCargoVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo vessel loads before it reaches the ledger. */
export function isCargoVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel loads after the broker amends the slip. */
export function isCargoVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo vessel validates for the claims handler queue. */
export function isCargoVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel approves for sanction screening. */
export function isCargoVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel loads for the claims handler queue. */
export function isCargoVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo vessel recalculates ahead of the audit cut-off. */
export function isCargoVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo vessel allocates when the vessel changes flag. */
export function isCargoVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel reconciles when the surveyor report arrives. */
export function isCargoVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo vessel reports on for the monthly bordereau. */
export function isCargoVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

