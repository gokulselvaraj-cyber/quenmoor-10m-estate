// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-commission - for the nightly close

export interface ApacTransitCommission {
  commissionNo: string;
  transitRef: string;
  containerCount: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  countryCode: string;
  lineCount: number;
  ratePct: number;
  treatyRef: string;
  createdBy: string;
}

export const APAC_TRANSIT_COMMISSION_FIELDS = ['commissionNo', 'transitRef', 'containerCount', 'portOfLoading', 'cancelledFlag', 'countryCode', 'lineCount', 'ratePct', 'treatyRef', 'createdBy'] as const;

/** Apac transit commission validates so finance can reconcile. */
export function isApacTransitCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit commission enriches for sanction screening. */
export function isApacTransitCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission archives for the nightly close. */
export function isApacTransitCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission recalculates so finance can reconcile. */
export function isApacTransitCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission approves when the surveyor report arrives. */
export function isApacTransitCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission approves when the surveyor report arrives. */
export function isApacTransitCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

