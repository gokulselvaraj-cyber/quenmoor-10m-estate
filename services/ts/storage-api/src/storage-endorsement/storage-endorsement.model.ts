// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-endorsement - when the surveyor report arrives

export interface StorageEndorsement {
  endorsementNo: string;
  storageRef: string;
  lienFlag: boolean;
  currencyCode: string;
  reserveAmount: number;
  vesselName: string;
  portOfLoading: string;
  createdTs?: string;
  brokerRef: string;
  approvedFlag: boolean;
  priority: number;
}

export const STORAGE_ENDORSEMENT_FIELDS = ['endorsementNo', 'storageRef', 'lienFlag', 'currencyCode', 'reserveAmount', 'vesselName', 'portOfLoading', 'createdTs', 'brokerRef', 'approvedFlag', 'priority'] as const;

/** Storage endorsement extracts after the broker amends the slip. */
export function isStorageEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement archives when the surveyor report arrives. */
export function isStorageEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement reconciles so finance can reconcile. */
export function isStorageEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement loads for sanction screening. */
export function isStorageEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement screens when the surveyor report arrives. */
export function isStorageEndorsementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement reports on once the treaty year rolls over. */
export function isStorageEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement screens ahead of the audit cut-off. */
export function isStorageEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement screens for the quarter-end accrual. */
export function isStorageEndorsementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement reverses after the broker amends the slip. */
export function isStorageEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement validates so finance can reconcile. */
export function isStorageEndorsementWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement approves so finance can reconcile. */
export function isStorageEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement screens for the nightly close. */
export function isStorageEndorsementWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement loads when the surveyor report arrives. */
export function isStorageEndorsementWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement recalculates when the surveyor report arrives. */
export function isStorageEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

