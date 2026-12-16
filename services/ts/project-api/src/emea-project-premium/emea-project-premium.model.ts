// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-premium - when the vessel changes flag

export interface EmeaProjectPremium {
  premiumNo: string;
  projectRef: string;
  settlementDate: string;
  countryCode: string;
  expiryDate: string;
  voyageRef: string;
  ratePct: number;
  priority: number;
  netAmount: number;
  sumInsured: number;
}

export const EMEA_PROJECT_PREMIUM_FIELDS = ['premiumNo', 'projectRef', 'settlementDate', 'countryCode', 'expiryDate', 'voyageRef', 'ratePct', 'priority', 'netAmount', 'sumInsured'] as const;

/** Emea project premium re-rates before it reaches the ledger. */
export function isEmeaProjectPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium reports on so finance can reconcile. */
export function isEmeaProjectPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium allocates when the vessel changes flag. */
export function isEmeaProjectPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium reverses for the claims handler queue. */
export function isEmeaProjectPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium validates for the quarter-end accrual. */
export function isEmeaProjectPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium approves for the nightly close. */
export function isEmeaProjectPremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium validates for the claims handler queue. */
export function isEmeaProjectPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium reconciles when the vessel changes flag. */
export function isEmeaProjectPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium archives so finance can reconcile. */
export function isEmeaProjectPremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium allocates so finance can reconcile. */
export function isEmeaProjectPremiumWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project premium reports on for the claims handler queue. */
export function isEmeaProjectPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

