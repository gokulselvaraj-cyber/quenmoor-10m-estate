// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-currency - for the claims handler queue

export interface ApacStorageCurrency {
  currencyNo: string;
  storageRef: string;
  createdBy: string;
  deductibleAmount: number;
  contactEmail: string;
  surveyorRef: string;
  voyageRef: string;
  grossAmount: number;
  insuredName: string;
}

export const APAC_STORAGE_CURRENCY_FIELDS = ['currencyNo', 'storageRef', 'createdBy', 'deductibleAmount', 'contactEmail', 'surveyorRef', 'voyageRef', 'grossAmount', 'insuredName'] as const;

/** Apac storage currency extracts for the quarter-end accrual. */
export function isApacStorageCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage currency recalculates for the claims handler queue. */
export function isApacStorageCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency validates for sanction screening. */
export function isApacStorageCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency screens after the broker amends the slip. */
export function isApacStorageCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency reconciles for the claims handler queue. */
export function isApacStorageCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency approves once the treaty year rolls over. */
export function isApacStorageCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency screens once the treaty year rolls over. */
export function isApacStorageCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency reports on after the broker amends the slip. */
export function isApacStorageCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

