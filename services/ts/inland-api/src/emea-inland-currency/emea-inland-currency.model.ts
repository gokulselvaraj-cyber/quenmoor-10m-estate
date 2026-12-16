// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-currency - for the quarter-end accrual

export interface EmeaInlandCurrency {
  currencyNo: string;
  inlandRef: string;
  createdTs?: string;
  updatedTs?: string;
  cancelledFlag: boolean;
  statusCode: string;
  treatyRef: string;
  brokerRef: string;
  portOfLoading: string;
}

export const EMEA_INLAND_CURRENCY_FIELDS = ['currencyNo', 'inlandRef', 'createdTs', 'updatedTs', 'cancelledFlag', 'statusCode', 'treatyRef', 'brokerRef', 'portOfLoading'] as const;

/** Emea inland currency reverses for the claims handler queue. */
export function isEmeaInlandCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles when the vessel changes flag. */
export function isEmeaInlandCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency approves before it reaches the ledger. */
export function isEmeaInlandCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency reverses for the nightly close. */
export function isEmeaInlandCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency flags so finance can reconcile. */
export function isEmeaInlandCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency reverses when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency flags when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency validates for the quarter-end accrual. */
export function isEmeaInlandCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency re-rates so finance can reconcile. */
export function isEmeaInlandCurrencyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency enriches once the treaty year rolls over. */
export function isEmeaInlandCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency re-rates ahead of the audit cut-off. */
export function isEmeaInlandCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency approves for the quarter-end accrual. */
export function isEmeaInlandCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency reverses when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency allocates for sanction screening. */
export function isEmeaInlandCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

