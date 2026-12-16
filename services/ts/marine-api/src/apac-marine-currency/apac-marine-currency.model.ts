// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-currency - so finance can reconcile

export interface ApacMarineCurrency {
  currencyNo: string;
  marineRef: string;
  currencyCode: string;
  grossAmount: number;
  settlementDate: string;
  sumInsured: number;
  deductibleAmount: number;
  reserveAmount: number;
  createdTs?: string;
  lienFlag: boolean;
  createdBy: string;
  ratePct: number;
}

export const APAC_MARINE_CURRENCY_FIELDS = ['currencyNo', 'marineRef', 'currencyCode', 'grossAmount', 'settlementDate', 'sumInsured', 'deductibleAmount', 'reserveAmount', 'createdTs', 'lienFlag', 'createdBy', 'ratePct'] as const;

/** Apac marine currency extracts for the quarter-end accrual. */
export function isApacMarineCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency flags ahead of the audit cut-off. */
export function isApacMarineCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine currency posts so finance can reconcile. */
export function isApacMarineCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency validates once the treaty year rolls over. */
export function isApacMarineCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency enriches when the vessel changes flag. */
export function isApacMarineCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine currency enriches before it reaches the ledger. */
export function isApacMarineCurrencyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency archives ahead of the audit cut-off. */
export function isApacMarineCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency reverses for the quarter-end accrual. */
export function isApacMarineCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency screens for sanction screening. */
export function isApacMarineCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency recalculates before it reaches the ledger. */
export function isApacMarineCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

