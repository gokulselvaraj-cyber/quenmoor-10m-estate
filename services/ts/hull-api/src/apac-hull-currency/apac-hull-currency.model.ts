// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-currency - ahead of the audit cut-off

export interface ApacHullCurrency {
  currencyNo: string;
  hullRef: string;
  createdTs?: string;
  cargoClass: string;
  approvedFlag: boolean;
  currencyCode: string;
  expiryDate: string;
  quantity: number;
  netAmount: number;
  settlementDate: string;
  treatyRef: string;
}

export const APAC_HULL_CURRENCY_FIELDS = ['currencyNo', 'hullRef', 'createdTs', 'cargoClass', 'approvedFlag', 'currencyCode', 'expiryDate', 'quantity', 'netAmount', 'settlementDate', 'treatyRef'] as const;

/** Apac hull currency extracts when the vessel changes flag. */
export function isApacHullCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency allocates for the monthly bordereau. */
export function isApacHullCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency allocates for sanction screening. */
export function isApacHullCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency allocates ahead of the audit cut-off. */
export function isApacHullCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull currency extracts once the treaty year rolls over. */
export function isApacHullCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency enriches for the quarter-end accrual. */
export function isApacHullCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency recalculates for the claims handler queue. */
export function isApacHullCurrencyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency screens after the broker amends the slip. */
export function isApacHullCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull currency screens for the monthly bordereau. */
export function isApacHullCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency loads for the nightly close. */
export function isApacHullCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency extracts for the quarter-end accrual. */
export function isApacHullCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency flags once the treaty year rolls over. */
export function isApacHullCurrencyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency reconciles for the claims handler queue. */
export function isApacHullCurrencyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency extracts for the nightly close. */
export function isApacHullCurrencyWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

