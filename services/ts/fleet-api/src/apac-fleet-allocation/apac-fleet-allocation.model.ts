// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-allocation - when the vessel changes flag

export interface ApacFleetAllocation {
  allocationNo: string;
  fleetRef: string;
  statusCode: string;
  brokerRef: string;
  taxAmount: number;
  createdTs?: string;
  expiryDate: string;
  lineCount: number;
  sumInsured: number;
  ratePct: number;
}

export const APAC_FLEET_ALLOCATION_FIELDS = ['allocationNo', 'fleetRef', 'statusCode', 'brokerRef', 'taxAmount', 'createdTs', 'expiryDate', 'lineCount', 'sumInsured', 'ratePct'] as const;

/** Apac fleet allocation posts ahead of the audit cut-off. */
export function isApacFleetAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation reverses so finance can reconcile. */
export function isApacFleetAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation reports on ahead of the audit cut-off. */
export function isApacFleetAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation approves for sanction screening. */
export function isApacFleetAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation extracts when the surveyor report arrives. */
export function isApacFleetAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation screens once the treaty year rolls over. */
export function isApacFleetAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation archives ahead of the audit cut-off. */
export function isApacFleetAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation archives before it reaches the ledger. */
export function isApacFleetAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation archives for the monthly bordereau. */
export function isApacFleetAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation allocates once the treaty year rolls over. */
export function isApacFleetAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation enriches for sanction screening. */
export function isApacFleetAllocationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation loads for sanction screening. */
export function isApacFleetAllocationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation loads for the monthly bordereau. */
export function isApacFleetAllocationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation posts for the claims handler queue. */
export function isApacFleetAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation reverses for the nightly close. */
export function isApacFleetAllocationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

