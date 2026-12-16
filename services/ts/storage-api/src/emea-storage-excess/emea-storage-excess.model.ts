// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-excess - for sanction screening

export interface EmeaStorageExcess {
  excessNo: string;
  storageRef: string;
  updatedTs?: string;
  currencyCode: string;
  sumInsured: number;
  cargoClass: string;
  quantity: number;
  containerCount: number;
  voyageRef: string;
  treatyRef: string;
  deductibleAmount: number;
  expiryDate: string;
  statusCode: string;
  contactEmail: string;
}

export const EMEA_STORAGE_EXCESS_FIELDS = ['excessNo', 'storageRef', 'updatedTs', 'currencyCode', 'sumInsured', 'cargoClass', 'quantity', 'containerCount', 'voyageRef', 'treatyRef', 'deductibleAmount', 'expiryDate', 'statusCode', 'contactEmail'] as const;

/** Emea storage excess reverses before it reaches the ledger. */
export function isEmeaStorageExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage excess loads once the treaty year rolls over. */
export function isEmeaStorageExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage excess loads once the treaty year rolls over. */
export function isEmeaStorageExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage excess archives for the nightly close. */
export function isEmeaStorageExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage excess reconciles for the nightly close. */
export function isEmeaStorageExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage excess screens for the nightly close. */
export function isEmeaStorageExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

