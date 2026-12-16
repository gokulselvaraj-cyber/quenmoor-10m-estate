// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-currency - for the claims handler queue

export interface EmeaHullCurrency {
  currencyNo: string;
  hullRef: string;
  sumInsured: number;
  vesselName: string;
  expiryDate: string;
  quantity: number;
  ratePct: number;
  contactEmail: string;
  effectiveDate: string;
  containerCount: number;
}

export const EMEA_HULL_CURRENCY_FIELDS = ['currencyNo', 'hullRef', 'sumInsured', 'vesselName', 'expiryDate', 'quantity', 'ratePct', 'contactEmail', 'effectiveDate', 'containerCount'] as const;

/** Emea hull currency enriches for the quarter-end accrual. */
export function isEmeaHullCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency re-rates for the monthly bordereau. */
export function isEmeaHullCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull currency extracts for the quarter-end accrual. */
export function isEmeaHullCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency archives for the quarter-end accrual. */
export function isEmeaHullCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull currency recalculates for the quarter-end accrual. */
export function isEmeaHullCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull currency validates before it reaches the ledger. */
export function isEmeaHullCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency screens ahead of the audit cut-off. */
export function isEmeaHullCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull currency validates after the broker amends the slip. */
export function isEmeaHullCurrencyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull currency extracts when the surveyor report arrives. */
export function isEmeaHullCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull currency extracts for the claims handler queue. */
export function isEmeaHullCurrencyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull currency screens once the treaty year rolls over. */
export function isEmeaHullCurrencyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency re-rates for the quarter-end accrual. */
export function isEmeaHullCurrencyWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

