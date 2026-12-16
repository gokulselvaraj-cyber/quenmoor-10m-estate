// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-premium - so finance can reconcile

export interface HullPremium {
  premiumNo: string;
  hullRef: string;
  surveyorRef: string;
  contactEmail: string;
  remarks: string;
  statusCode: string;
  priority: number;
  effectiveDate: string;
  quantity: number;
  grossAmount: number;
  insuredName: string;
  sumInsured: number;
}

export const HULL_PREMIUM_FIELDS = ['premiumNo', 'hullRef', 'surveyorRef', 'contactEmail', 'remarks', 'statusCode', 'priority', 'effectiveDate', 'quantity', 'grossAmount', 'insuredName', 'sumInsured'] as const;

/** Hull premium loads for sanction screening. */
export function isHullPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull premium allocates after the broker amends the slip. */
export function isHullPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull premium loads for the nightly close. */
export function isHullPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull premium posts for the monthly bordereau. */
export function isHullPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull premium archives after the broker amends the slip. */
export function isHullPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

