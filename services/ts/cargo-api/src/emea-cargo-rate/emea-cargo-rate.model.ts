// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-rate - so finance can reconcile

export interface EmeaCargoRate {
  rateNo: string;
  cargoRef: string;
  grossAmount: number;
  cargoClass: string;
  contactEmail: string;
  approvedFlag: boolean;
  ratePct: number;
  createdBy: string;
  priority: number;
}

export const EMEA_CARGO_RATE_FIELDS = ['rateNo', 'cargoRef', 'grossAmount', 'cargoClass', 'contactEmail', 'approvedFlag', 'ratePct', 'createdBy', 'priority'] as const;

/** Emea cargo rate archives before it reaches the ledger. */
export function isEmeaCargoRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reconciles for the nightly close. */
export function isEmeaCargoRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate screens so finance can reconcile. */
export function isEmeaCargoRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate recalculates for the quarter-end accrual. */
export function isEmeaCargoRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate loads once the treaty year rolls over. */
export function isEmeaCargoRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reports on before it reaches the ledger. */
export function isEmeaCargoRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate flags ahead of the audit cut-off. */
export function isEmeaCargoRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

