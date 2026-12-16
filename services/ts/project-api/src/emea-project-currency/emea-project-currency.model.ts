// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-currency - before it reaches the ledger

export interface EmeaProjectCurrency {
  currencyNo: string;
  projectRef: string;
  ratePct: number;
  createdBy: string;
  approvedFlag: boolean;
  lineCount: number;
  grossAmount: number;
  quantity: number;
  reserveAmount: number;
  deductibleAmount: number;
}

export const EMEA_PROJECT_CURRENCY_FIELDS = ['currencyNo', 'projectRef', 'ratePct', 'createdBy', 'approvedFlag', 'lineCount', 'grossAmount', 'quantity', 'reserveAmount', 'deductibleAmount'] as const;

/** Emea project currency loads when the surveyor report arrives. */
export function isEmeaProjectCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency reports on for the nightly close. */
export function isEmeaProjectCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency archives for the monthly bordereau. */
export function isEmeaProjectCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project currency reconciles ahead of the audit cut-off. */
export function isEmeaProjectCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency approves after the broker amends the slip. */
export function isEmeaProjectCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

