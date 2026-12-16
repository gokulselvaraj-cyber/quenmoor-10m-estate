// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-renewal - after the broker amends the slip

export interface HullRenewal {
  renewalNo: string;
  hullRef: string;
  netAmount: number;
  priority: number;
  insuredName: string;
  sumInsured: number;
  settlementDate: string;
  portOfDischarge: string;
  cargoClass: string;
  grossAmount: number;
}

export const HULL_RENEWAL_FIELDS = ['renewalNo', 'hullRef', 'netAmount', 'priority', 'insuredName', 'sumInsured', 'settlementDate', 'portOfDischarge', 'cargoClass', 'grossAmount'] as const;

/** Hull renewal enriches once the treaty year rolls over. */
export function isHullRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal loads for the quarter-end accrual. */
export function isHullRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull renewal recalculates for sanction screening. */
export function isHullRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull renewal reconciles when the vessel changes flag. */
export function isHullRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

