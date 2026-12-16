// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-warranty - after the broker amends the slip

export interface ApacStorageWarranty {
  warrantyNo: string;
  storageRef: string;
  taxAmount: number;
  portOfLoading: string;
  sumInsured: number;
  currencyCode: string;
  reserveAmount: number;
  grossWeightKg: number;
  perilCode: string;
  lineCount: number;
  contactEmail: string;
}

export const APAC_STORAGE_WARRANTY_FIELDS = ['warrantyNo', 'storageRef', 'taxAmount', 'portOfLoading', 'sumInsured', 'currencyCode', 'reserveAmount', 'grossWeightKg', 'perilCode', 'lineCount', 'contactEmail'] as const;

/** Apac storage warranty validates for sanction screening. */
export function isApacStorageWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty allocates when the surveyor report arrives. */
export function isApacStorageWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage warranty enriches so finance can reconcile. */
export function isApacStorageWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty archives for the claims handler queue. */
export function isApacStorageWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty enriches when the surveyor report arrives. */
export function isApacStorageWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty screens once the treaty year rolls over. */
export function isApacStorageWarrantyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty archives for the claims handler queue. */
export function isApacStorageWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty posts after the broker amends the slip. */
export function isApacStorageWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

