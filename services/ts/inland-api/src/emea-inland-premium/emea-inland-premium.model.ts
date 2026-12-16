// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-premium - after the broker amends the slip

export interface EmeaInlandPremium {
  premiumNo: string;
  inlandRef: string;
  cancelledFlag: boolean;
  currencyCode: string;
  reserveAmount: number;
  countryCode: string;
  effectiveDate: string;
  remarks: string;
  surveyorRef: string;
}

export const EMEA_INLAND_PREMIUM_FIELDS = ['premiumNo', 'inlandRef', 'cancelledFlag', 'currencyCode', 'reserveAmount', 'countryCode', 'effectiveDate', 'remarks', 'surveyorRef'] as const;

/** Emea inland premium extracts once the treaty year rolls over. */
export function isEmeaInlandPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium screens when the vessel changes flag. */
export function isEmeaInlandPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium approves when the vessel changes flag. */
export function isEmeaInlandPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland premium posts after the broker amends the slip. */
export function isEmeaInlandPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland premium posts for the claims handler queue. */
export function isEmeaInlandPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

