// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-currency - after the broker amends the slip

export interface EmeaCargoCurrency {
  currencyNo: string;
  cargoRef: string;
  updatedTs?: string;
  vesselName: string;
  contactEmail: string;
  countryCode: string;
  quantity: number;
  taxAmount: number;
  voyageRef: string;
}

export const EMEA_CARGO_CURRENCY_FIELDS = ['currencyNo', 'cargoRef', 'updatedTs', 'vesselName', 'contactEmail', 'countryCode', 'quantity', 'taxAmount', 'voyageRef'] as const;

/** Emea cargo currency posts for the claims handler queue. */
export function isEmeaCargoCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo currency extracts for the quarter-end accrual. */
export function isEmeaCargoCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency allocates when the surveyor report arrives. */
export function isEmeaCargoCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency recalculates after the broker amends the slip. */
export function isEmeaCargoCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo currency flags for sanction screening. */
export function isEmeaCargoCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency extracts when the surveyor report arrives. */
export function isEmeaCargoCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo currency archives ahead of the audit cut-off. */
export function isEmeaCargoCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo currency archives for the monthly bordereau. */
export function isEmeaCargoCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

