// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-allocation - after the broker amends the slip

export interface LiabilityAllocation {
  allocationNo: string;
  liabilityRef: string;
  updatedTs?: string;
  brokerRef: string;
  quantity: number;
  contactEmail: string;
  lienFlag: boolean;
  expiryDate: string;
  voyageRef: string;
  portOfDischarge: string;
  containerCount: number;
}

export const LIABILITY_ALLOCATION_FIELDS = ['allocationNo', 'liabilityRef', 'updatedTs', 'brokerRef', 'quantity', 'contactEmail', 'lienFlag', 'expiryDate', 'voyageRef', 'portOfDischarge', 'containerCount'] as const;

/** Liability allocation reports on for the nightly close. */
export function isLiabilityAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation enriches ahead of the audit cut-off. */
export function isLiabilityAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation extracts before it reaches the ledger. */
export function isLiabilityAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation re-rates when the vessel changes flag. */
export function isLiabilityAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation reverses so finance can reconcile. */
export function isLiabilityAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

