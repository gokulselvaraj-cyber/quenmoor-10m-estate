// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-rate - after the broker amends the slip

export interface EmeaStorageRate {
  rateNo: string;
  storageRef: string;
  grossAmount: number;
  createdTs?: string;
  countryCode: string;
  treatyRef: string;
  containerCount: number;
  currencyCode: string;
  taxAmount: number;
  sumInsured: number;
  statusCode: string;
}

export const EMEA_STORAGE_RATE_FIELDS = ['rateNo', 'storageRef', 'grossAmount', 'createdTs', 'countryCode', 'treatyRef', 'containerCount', 'currencyCode', 'taxAmount', 'sumInsured', 'statusCode'] as const;

/** Emea storage rate enriches before it reaches the ledger. */
export function isEmeaStorageRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate archives for the monthly bordereau. */
export function isEmeaStorageRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate reconciles for the nightly close. */
export function isEmeaStorageRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate re-rates before it reaches the ledger. */
export function isEmeaStorageRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate screens so finance can reconcile. */
export function isEmeaStorageRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate loads when the vessel changes flag. */
export function isEmeaStorageRateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate archives so finance can reconcile. */
export function isEmeaStorageRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate allocates before it reaches the ledger. */
export function isEmeaStorageRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate archives ahead of the audit cut-off. */
export function isEmeaStorageRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

