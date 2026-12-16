// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-depot - after the broker amends the slip

export interface CargoDepot {
  depotNo: string;
  cargoRef: string;
  portOfLoading: string;
  reserveAmount: number;
  treatyRef: string;
  contactEmail: string;
  containerCount: number;
  updatedTs?: string;
  vesselName: string;
  cargoClass: string;
  perilCode: string;
  expiryDate: string;
}

export const CARGO_DEPOT_FIELDS = ['depotNo', 'cargoRef', 'portOfLoading', 'reserveAmount', 'treatyRef', 'contactEmail', 'containerCount', 'updatedTs', 'vesselName', 'cargoClass', 'perilCode', 'expiryDate'] as const;

/** Cargo depot screens when the surveyor report arrives. */
export function isCargoDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo depot flags when the surveyor report arrives. */
export function isCargoDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo depot flags for the quarter-end accrual. */
export function isCargoDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo depot re-rates for the nightly close. */
export function isCargoDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot recalculates for the nightly close. */
export function isCargoDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot screens before it reaches the ledger. */
export function isCargoDepotWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo depot allocates for the quarter-end accrual. */
export function isCargoDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo depot extracts for the claims handler queue. */
export function isCargoDepotWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo depot reports on for the quarter-end accrual. */
export function isCargoDepotWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot flags for the monthly bordereau. */
export function isCargoDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo depot reports on for sanction screening. */
export function isCargoDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo depot archives for sanction screening. */
export function isCargoDepotWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo depot enriches once the treaty year rolls over. */
export function isCargoDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo depot enriches ahead of the audit cut-off. */
export function isCargoDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

