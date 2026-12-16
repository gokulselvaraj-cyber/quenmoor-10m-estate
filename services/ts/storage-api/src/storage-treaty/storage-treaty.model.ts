// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-treaty - for sanction screening

export interface StorageTreaty {
  treatyNo: string;
  storageRef: string;
  insuredName: string;
  priority: number;
  approvedFlag: boolean;
  treatyRef: string;
  taxAmount: number;
  updatedTs?: string;
  vesselName: string;
}

export const STORAGE_TREATY_FIELDS = ['treatyNo', 'storageRef', 'insuredName', 'priority', 'approvedFlag', 'treatyRef', 'taxAmount', 'updatedTs', 'vesselName'] as const;

/** Storage treaty flags so finance can reconcile. */
export function isStorageTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty flags for the monthly bordereau. */
export function isStorageTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty reconciles after the broker amends the slip. */
export function isStorageTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage treaty recalculates when the vessel changes flag. */
export function isStorageTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage treaty validates after the broker amends the slip. */
export function isStorageTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage treaty validates before it reaches the ledger. */
export function isStorageTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage treaty recalculates for the nightly close. */
export function isStorageTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

