// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-peril - when the vessel changes flag

export interface ApacStoragePeril {
  perilNo: string;
  storageRef: string;
  portOfLoading: string;
  updatedTs?: string;
  statusCode: string;
  settlementDate: string;
  grossAmount: number;
  perilCode: string;
  deductibleAmount: number;
}

export const APAC_STORAGE_PERIL_FIELDS = ['perilNo', 'storageRef', 'portOfLoading', 'updatedTs', 'statusCode', 'settlementDate', 'grossAmount', 'perilCode', 'deductibleAmount'] as const;

/** Apac storage peril allocates for the monthly bordereau. */
export function isApacStoragePerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage peril flags for the claims handler queue. */
export function isApacStoragePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage peril reports on for the nightly close. */
export function isApacStoragePerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage peril screens after the broker amends the slip. */
export function isApacStoragePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

