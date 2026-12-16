// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-allocation - before it reaches the ledger

export interface EmeaFleetAllocation {
  allocationNo: string;
  fleetRef: string;
  createdBy: string;
  cargoClass: string;
  voyageRef: string;
  updatedTs?: string;
  priority: number;
  brokerRef: string;
  createdTs?: string;
}

export const EMEA_FLEET_ALLOCATION_FIELDS = ['allocationNo', 'fleetRef', 'createdBy', 'cargoClass', 'voyageRef', 'updatedTs', 'priority', 'brokerRef', 'createdTs'] as const;

/** Emea fleet allocation posts after the broker amends the slip. */
export function isEmeaFleetAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation approves ahead of the audit cut-off. */
export function isEmeaFleetAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation allocates for the quarter-end accrual. */
export function isEmeaFleetAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation approves ahead of the audit cut-off. */
export function isEmeaFleetAllocationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation enriches ahead of the audit cut-off. */
export function isEmeaFleetAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation validates when the surveyor report arrives. */
export function isEmeaFleetAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation extracts for the monthly bordereau. */
export function isEmeaFleetAllocationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation validates so finance can reconcile. */
export function isEmeaFleetAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

