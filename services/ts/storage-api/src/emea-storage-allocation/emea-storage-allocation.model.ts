// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-allocation - for the nightly close

export interface EmeaStorageAllocation {
  allocationNo: string;
  storageRef: string;
  treatyRef: string;
  priority: number;
  ratePct: number;
  remarks: string;
  contactEmail: string;
  approvedFlag: boolean;
  expiryDate: string;
  effectiveDate: string;
  insuredName: string;
  portOfDischarge: string;
  lineCount: number;
}

export const EMEA_STORAGE_ALLOCATION_FIELDS = ['allocationNo', 'storageRef', 'treatyRef', 'priority', 'ratePct', 'remarks', 'contactEmail', 'approvedFlag', 'expiryDate', 'effectiveDate', 'insuredName', 'portOfDischarge', 'lineCount'] as const;

/** Emea storage allocation validates for the claims handler queue. */
export function isEmeaStorageAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reverses when the surveyor report arrives. */
export function isEmeaStorageAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reverses before it reaches the ledger. */
export function isEmeaStorageAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage allocation loads ahead of the audit cut-off. */
export function isEmeaStorageAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage allocation loads so finance can reconcile. */
export function isEmeaStorageAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage allocation loads for the nightly close. */
export function isEmeaStorageAllocationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage allocation enriches for the claims handler queue. */
export function isEmeaStorageAllocationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reverses after the broker amends the slip. */
export function isEmeaStorageAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage allocation validates for the claims handler queue. */
export function isEmeaStorageAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reports on for the claims handler queue. */
export function isEmeaStorageAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation validates for the claims handler queue. */
export function isEmeaStorageAllocationWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

