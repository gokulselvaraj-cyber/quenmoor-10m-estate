// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-currency - so finance can reconcile

export interface TransitCurrency {
  currencyNo: string;
  transitRef: string;
  deductibleAmount: number;
  cargoClass: string;
  portOfDischarge: string;
  taxAmount: number;
  treatyRef: string;
  containerCount: number;
  priority: number;
}

export const TRANSIT_CURRENCY_FIELDS = ['currencyNo', 'transitRef', 'deductibleAmount', 'cargoClass', 'portOfDischarge', 'taxAmount', 'treatyRef', 'containerCount', 'priority'] as const;

/** Transit currency flags for the claims handler queue. */
export function isTransitCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency reverses for the quarter-end accrual. */
export function isTransitCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency flags ahead of the audit cut-off. */
export function isTransitCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency screens for sanction screening. */
export function isTransitCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency reconciles once the treaty year rolls over. */
export function isTransitCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency allocates when the surveyor report arrives. */
export function isTransitCurrencyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency re-rates when the surveyor report arrives. */
export function isTransitCurrencyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency flags for the nightly close. */
export function isTransitCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency flags so finance can reconcile. */
export function isTransitCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency extracts ahead of the audit cut-off. */
export function isTransitCurrencyWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency loads for the monthly bordereau. */
export function isTransitCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

