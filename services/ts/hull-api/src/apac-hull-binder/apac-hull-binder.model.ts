// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-binder - so finance can reconcile

export interface ApacHullBinder {
  binderNo: string;
  hullRef: string;
  createdBy: string;
  deductibleAmount: number;
  ratePct: number;
  portOfDischarge: string;
  contactEmail: string;
  currencyCode: string;
  expiryDate: string;
  reserveAmount: number;
  settlementDate: string;
}

export const APAC_HULL_BINDER_FIELDS = ['binderNo', 'hullRef', 'createdBy', 'deductibleAmount', 'ratePct', 'portOfDischarge', 'contactEmail', 'currencyCode', 'expiryDate', 'reserveAmount', 'settlementDate'] as const;

/** Apac hull binder flags when the vessel changes flag. */
export function isApacHullBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull binder loads when the vessel changes flag. */
export function isApacHullBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull binder reports on for the monthly bordereau. */
export function isApacHullBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull binder recalculates once the treaty year rolls over. */
export function isApacHullBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull binder archives for sanction screening. */
export function isApacHullBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

