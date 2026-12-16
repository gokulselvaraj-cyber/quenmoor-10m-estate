// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-allocation - after the broker amends the slip

export interface ApacStorageAllocation {
  allocationNo: string;
  storageRef: string;
  taxAmount: number;
  grossAmount: number;
  treatyRef: string;
  deductibleAmount: number;
  perilCode: string;
  updatedTs?: string;
  lienFlag: boolean;
  ratePct: number;
  netAmount: number;
  portOfLoading: string;
  approvedFlag: boolean;
}

export const APAC_STORAGE_ALLOCATION_FIELDS = ['allocationNo', 'storageRef', 'taxAmount', 'grossAmount', 'treatyRef', 'deductibleAmount', 'perilCode', 'updatedTs', 'lienFlag', 'ratePct', 'netAmount', 'portOfLoading', 'approvedFlag'] as const;

/** Apac storage allocation reports on for the nightly close. */
export function isApacStorageAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation archives when the vessel changes flag. */
export function isApacStorageAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation loads so finance can reconcile. */
export function isApacStorageAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation re-rates when the surveyor report arrives. */
export function isApacStorageAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation posts when the vessel changes flag. */
export function isApacStorageAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation reverses once the treaty year rolls over. */
export function isApacStorageAllocationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation enriches for sanction screening. */
export function isApacStorageAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation re-rates for the monthly bordereau. */
export function isApacStorageAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation extracts when the vessel changes flag. */
export function isApacStorageAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation reconciles once the treaty year rolls over. */
export function isApacStorageAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation allocates for the nightly close. */
export function isApacStorageAllocationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation reverses for the monthly bordereau. */
export function isApacStorageAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation approves ahead of the audit cut-off. */
export function isApacStorageAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation loads for sanction screening. */
export function isApacStorageAllocationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

