// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-premium - for the monthly bordereau

export interface ApacStoragePremium {
  premiumNo: string;
  storageRef: string;
  remarks: string;
  lienFlag: boolean;
  lineCount: number;
  portOfLoading: string;
  contactEmail: string;
  countryCode: string;
  ratePct: number;
  grossAmount: number;
  currencyCode: string;
  surveyorRef: string;
  quantity: number;
}

export const APAC_STORAGE_PREMIUM_FIELDS = ['premiumNo', 'storageRef', 'remarks', 'lienFlag', 'lineCount', 'portOfLoading', 'contactEmail', 'countryCode', 'ratePct', 'grossAmount', 'currencyCode', 'surveyorRef', 'quantity'] as const;

/** Apac storage premium screens for the claims handler queue. */
export function isApacStoragePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium reports on for the monthly bordereau. */
export function isApacStoragePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium loads ahead of the audit cut-off. */
export function isApacStoragePremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium approves for the quarter-end accrual. */
export function isApacStoragePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium allocates for the monthly bordereau. */
export function isApacStoragePremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium re-rates for the claims handler queue. */
export function isApacStoragePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium archives for the claims handler queue. */
export function isApacStoragePremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium loads before it reaches the ledger. */
export function isApacStoragePremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium loads for sanction screening. */
export function isApacStoragePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium reconciles for sanction screening. */
export function isApacStoragePremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium flags for the quarter-end accrual. */
export function isApacStoragePremiumWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

