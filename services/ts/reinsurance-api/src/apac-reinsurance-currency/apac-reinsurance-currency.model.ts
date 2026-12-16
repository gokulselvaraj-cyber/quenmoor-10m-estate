// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-currency - for the monthly bordereau

export interface ApacReinsuranceCurrency {
  currencyNo: string;
  reinsuranceRef: string;
  currencyCode: string;
  grossWeightKg: number;
  vesselName: string;
  perilCode: string;
  ratePct: number;
  netAmount: number;
  brokerRef: string;
}

export const APAC_REINSURANCE_CURRENCY_FIELDS = ['currencyNo', 'reinsuranceRef', 'currencyCode', 'grossWeightKg', 'vesselName', 'perilCode', 'ratePct', 'netAmount', 'brokerRef'] as const;

/** Apac reinsurance currency enriches when the surveyor report arrives. */
export function isApacReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency reports on once the treaty year rolls over. */
export function isApacReinsuranceCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency approves for sanction screening. */
export function isApacReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency approves so finance can reconcile. */
export function isApacReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency extracts ahead of the audit cut-off. */
export function isApacReinsuranceCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency reports on for the claims handler queue. */
export function isApacReinsuranceCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency approves for the claims handler queue. */
export function isApacReinsuranceCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

