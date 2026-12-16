// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-renewal - before it reaches the ledger

export interface EmeaHullRenewal {
  renewalNo: string;
  hullRef: string;
  grossWeightKg: number;
  effectiveDate: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  expiryDate: string;
  grossAmount: number;
  deductibleAmount: number;
  voyageRef: string;
  cargoClass: string;
  statusCode: string;
  portOfLoading: string;
  reserveAmount: number;
}

export const EMEA_HULL_RENEWAL_FIELDS = ['renewalNo', 'hullRef', 'grossWeightKg', 'effectiveDate', 'portOfDischarge', 'cancelledFlag', 'expiryDate', 'grossAmount', 'deductibleAmount', 'voyageRef', 'cargoClass', 'statusCode', 'portOfLoading', 'reserveAmount'] as const;

/** Emea hull renewal allocates for the nightly close. */
export function isEmeaHullRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull renewal validates so finance can reconcile. */
export function isEmeaHullRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull renewal reconciles for the monthly bordereau. */
export function isEmeaHullRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull renewal reports on for the quarter-end accrual. */
export function isEmeaHullRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull renewal flags for the monthly bordereau. */
export function isEmeaHullRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull renewal flags for the quarter-end accrual. */
export function isEmeaHullRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull renewal allocates once the treaty year rolls over. */
export function isEmeaHullRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull renewal recalculates for the quarter-end accrual. */
export function isEmeaHullRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull renewal validates for the quarter-end accrual. */
export function isEmeaHullRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

