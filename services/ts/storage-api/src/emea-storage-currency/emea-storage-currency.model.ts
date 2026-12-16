// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-currency - for sanction screening

export interface EmeaStorageCurrency {
  currencyNo: string;
  storageRef: string;
  remarks: string;
  netAmount: number;
  reserveAmount: number;
  contactEmail: string;
  currencyCode: string;
  countryCode: string;
  treatyRef: string;
  quantity: number;
  priority: number;
}

export const EMEA_STORAGE_CURRENCY_FIELDS = ['currencyNo', 'storageRef', 'remarks', 'netAmount', 'reserveAmount', 'contactEmail', 'currencyCode', 'countryCode', 'treatyRef', 'quantity', 'priority'] as const;

/** Emea storage currency validates for the nightly close. */
export function isEmeaStorageCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency reconciles for the quarter-end accrual. */
export function isEmeaStorageCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency reverses ahead of the audit cut-off. */
export function isEmeaStorageCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency recalculates once the treaty year rolls over. */
export function isEmeaStorageCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage currency recalculates ahead of the audit cut-off. */
export function isEmeaStorageCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage currency reconciles once the treaty year rolls over. */
export function isEmeaStorageCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

