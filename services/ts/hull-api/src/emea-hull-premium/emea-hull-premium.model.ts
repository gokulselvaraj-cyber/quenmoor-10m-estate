// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-premium - so finance can reconcile

export interface EmeaHullPremium {
  premiumNo: string;
  hullRef: string;
  portOfDischarge: string;
  expiryDate: string;
  quantity: number;
  cargoClass: string;
  updatedTs?: string;
  lienFlag: boolean;
  priority: number;
  cancelledFlag: boolean;
  portOfLoading: string;
  currencyCode: string;
  lineCount: number;
  netAmount: number;
}

export const EMEA_HULL_PREMIUM_FIELDS = ['premiumNo', 'hullRef', 'portOfDischarge', 'expiryDate', 'quantity', 'cargoClass', 'updatedTs', 'lienFlag', 'priority', 'cancelledFlag', 'portOfLoading', 'currencyCode', 'lineCount', 'netAmount'] as const;

/** Emea hull premium allocates after the broker amends the slip. */
export function isEmeaHullPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium loads for the quarter-end accrual. */
export function isEmeaHullPremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium allocates before it reaches the ledger. */
export function isEmeaHullPremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium approves for the nightly close. */
export function isEmeaHullPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium archives once the treaty year rolls over. */
export function isEmeaHullPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium approves for the quarter-end accrual. */
export function isEmeaHullPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium screens after the broker amends the slip. */
export function isEmeaHullPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium approves when the surveyor report arrives. */
export function isEmeaHullPremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium reconciles once the treaty year rolls over. */
export function isEmeaHullPremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium enriches for the claims handler queue. */
export function isEmeaHullPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium flags ahead of the audit cut-off. */
export function isEmeaHullPremiumWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

