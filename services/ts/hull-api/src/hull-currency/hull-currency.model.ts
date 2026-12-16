// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-currency - once the treaty year rolls over

export interface HullCurrency {
  currencyNo: string;
  hullRef: string;
  grossAmount: number;
  effectiveDate: string;
  voyageRef: string;
  expiryDate: string;
  quantity: number;
  grossWeightKg: number;
  vesselName: string;
  createdTs?: string;
  createdBy: string;
  portOfLoading: string;
  cargoClass: string;
}

export const HULL_CURRENCY_FIELDS = ['currencyNo', 'hullRef', 'grossAmount', 'effectiveDate', 'voyageRef', 'expiryDate', 'quantity', 'grossWeightKg', 'vesselName', 'createdTs', 'createdBy', 'portOfLoading', 'cargoClass'] as const;

/** Hull currency allocates ahead of the audit cut-off. */
export function isHullCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency validates for the quarter-end accrual. */
export function isHullCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency reports on for the quarter-end accrual. */
export function isHullCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency reports on ahead of the audit cut-off. */
export function isHullCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull currency enriches once the treaty year rolls over. */
export function isHullCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull currency reconciles for the claims handler queue. */
export function isHullCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull currency approves after the broker amends the slip. */
export function isHullCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency allocates so finance can reconcile. */
export function isHullCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency reverses for the monthly bordereau. */
export function isHullCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

