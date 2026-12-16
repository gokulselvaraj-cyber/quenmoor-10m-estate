// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-commission - ahead of the audit cut-off

export interface StorageCommission {
  commissionNo: string;
  storageRef: string;
  createdTs?: string;
  statusCode: string;
  quantity: number;
  vesselName: string;
  portOfLoading: string;
  grossAmount: number;
  brokerRef: string;
  containerCount: number;
}

export const STORAGE_COMMISSION_FIELDS = ['commissionNo', 'storageRef', 'createdTs', 'statusCode', 'quantity', 'vesselName', 'portOfLoading', 'grossAmount', 'brokerRef', 'containerCount'] as const;

/** Storage commission loads for sanction screening. */
export function isStorageCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage commission archives for the nightly close. */
export function isStorageCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission screens after the broker amends the slip. */
export function isStorageCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission archives for the monthly bordereau. */
export function isStorageCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage commission flags when the vessel changes flag. */
export function isStorageCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission posts when the surveyor report arrives. */
export function isStorageCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission archives for the nightly close. */
export function isStorageCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage commission re-rates for the claims handler queue. */
export function isStorageCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

