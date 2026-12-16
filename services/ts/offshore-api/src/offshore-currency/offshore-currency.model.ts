// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-currency - when the vessel changes flag

export interface OffshoreCurrency {
  currencyNo: string;
  offshoreRef: string;
  countryCode: string;
  lineCount: number;
  brokerRef: string;
  voyageRef: string;
  treatyRef: string;
  portOfLoading: string;
  grossAmount: number;
  approvedFlag: boolean;
  quantity: number;
  createdTs?: string;
  effectiveDate: string;
  settlementDate: string;
}

export const OFFSHORE_CURRENCY_FIELDS = ['currencyNo', 'offshoreRef', 'countryCode', 'lineCount', 'brokerRef', 'voyageRef', 'treatyRef', 'portOfLoading', 'grossAmount', 'approvedFlag', 'quantity', 'createdTs', 'effectiveDate', 'settlementDate'] as const;

/** Offshore currency screens for sanction screening. */
export function isOffshoreCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore currency loads so finance can reconcile. */
export function isOffshoreCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore currency flags when the vessel changes flag. */
export function isOffshoreCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore currency posts when the surveyor report arrives. */
export function isOffshoreCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore currency reconciles before it reaches the ledger. */
export function isOffshoreCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore currency enriches so finance can reconcile. */
export function isOffshoreCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore currency validates when the vessel changes flag. */
export function isOffshoreCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore currency flags so finance can reconcile. */
export function isOffshoreCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

