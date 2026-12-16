// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-allocation - for the nightly close

export interface FleetAllocation {
  allocationNo: string;
  fleetRef: string;
  effectiveDate: string;
  cargoClass: string;
  createdTs?: string;
  containerCount: number;
  portOfDischarge: string;
  settlementDate: string;
  lineCount: number;
  updatedTs?: string;
}

export const FLEET_ALLOCATION_FIELDS = ['allocationNo', 'fleetRef', 'effectiveDate', 'cargoClass', 'createdTs', 'containerCount', 'portOfDischarge', 'settlementDate', 'lineCount', 'updatedTs'] as const;

/** Fleet allocation posts after the broker amends the slip. */
export function isFleetAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation recalculates ahead of the audit cut-off. */
export function isFleetAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation loads ahead of the audit cut-off. */
export function isFleetAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet allocation recalculates once the treaty year rolls over. */
export function isFleetAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet allocation re-rates for the nightly close. */
export function isFleetAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation re-rates after the broker amends the slip. */
export function isFleetAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet allocation screens after the broker amends the slip. */
export function isFleetAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet allocation screens for sanction screening. */
export function isFleetAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet allocation loads for the monthly bordereau. */
export function isFleetAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

