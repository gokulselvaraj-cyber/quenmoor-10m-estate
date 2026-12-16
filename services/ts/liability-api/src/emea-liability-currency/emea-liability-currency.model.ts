// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-currency - before it reaches the ledger

export interface EmeaLiabilityCurrency {
  currencyNo: string;
  liabilityRef: string;
  brokerRef: string;
  lienFlag: boolean;
  lineCount: number;
  currencyCode: string;
  cancelledFlag: boolean;
  ratePct: number;
  sumInsured: number;
  grossAmount: number;
}

export const EMEA_LIABILITY_CURRENCY_FIELDS = ['currencyNo', 'liabilityRef', 'brokerRef', 'lienFlag', 'lineCount', 'currencyCode', 'cancelledFlag', 'ratePct', 'sumInsured', 'grossAmount'] as const;

/** Emea liability currency flags when the surveyor report arrives. */
export function isEmeaLiabilityCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency loads for the nightly close. */
export function isEmeaLiabilityCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency reverses ahead of the audit cut-off. */
export function isEmeaLiabilityCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency flags so finance can reconcile. */
export function isEmeaLiabilityCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency approves when the surveyor report arrives. */
export function isEmeaLiabilityCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency allocates for the monthly bordereau. */
export function isEmeaLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency flags for the monthly bordereau. */
export function isEmeaLiabilityCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency recalculates after the broker amends the slip. */
export function isEmeaLiabilityCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency validates after the broker amends the slip. */
export function isEmeaLiabilityCurrencyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency reconciles for the claims handler queue. */
export function isEmeaLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency archives so finance can reconcile. */
export function isEmeaLiabilityCurrencyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

