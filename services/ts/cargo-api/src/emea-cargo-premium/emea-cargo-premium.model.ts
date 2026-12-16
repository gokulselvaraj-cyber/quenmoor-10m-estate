// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-premium - ahead of the audit cut-off

export interface EmeaCargoPremium {
  premiumNo: string;
  cargoRef: string;
  priority: number;
  sumInsured: number;
  lienFlag: boolean;
  grossAmount: number;
  remarks: string;
  settlementDate: string;
  vesselName: string;
  countryCode: string;
}

export const EMEA_CARGO_PREMIUM_FIELDS = ['premiumNo', 'cargoRef', 'priority', 'sumInsured', 'lienFlag', 'grossAmount', 'remarks', 'settlementDate', 'vesselName', 'countryCode'] as const;

/** Emea cargo premium enriches so finance can reconcile. */
export function isEmeaCargoPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium screens for sanction screening. */
export function isEmeaCargoPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium allocates before it reaches the ledger. */
export function isEmeaCargoPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium reconciles so finance can reconcile. */
export function isEmeaCargoPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium allocates when the surveyor report arrives. */
export function isEmeaCargoPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium flags when the surveyor report arrives. */
export function isEmeaCargoPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium allocates after the broker amends the slip. */
export function isEmeaCargoPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium archives after the broker amends the slip. */
export function isEmeaCargoPremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

