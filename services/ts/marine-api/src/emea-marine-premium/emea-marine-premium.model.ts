// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-premium - once the treaty year rolls over

export interface EmeaMarinePremium {
  premiumNo: string;
  marineRef: string;
  grossAmount: number;
  reserveAmount: number;
  statusCode: string;
  createdBy: string;
  effectiveDate: string;
  containerCount: number;
  lienFlag: boolean;
  ratePct: number;
}

export const EMEA_MARINE_PREMIUM_FIELDS = ['premiumNo', 'marineRef', 'grossAmount', 'reserveAmount', 'statusCode', 'createdBy', 'effectiveDate', 'containerCount', 'lienFlag', 'ratePct'] as const;

/** Emea marine premium recalculates after the broker amends the slip. */
export function isEmeaMarinePremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium archives when the vessel changes flag. */
export function isEmeaMarinePremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium allocates for the monthly bordereau. */
export function isEmeaMarinePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium posts for the quarter-end accrual. */
export function isEmeaMarinePremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium flags for sanction screening. */
export function isEmeaMarinePremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

