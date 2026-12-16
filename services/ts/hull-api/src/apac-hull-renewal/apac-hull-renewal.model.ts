// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-renewal - for the claims handler queue

export interface ApacHullRenewal {
  renewalNo: string;
  hullRef: string;
  netAmount: number;
  countryCode: string;
  cancelledFlag: boolean;
  createdTs?: string;
  brokerRef: string;
  lienFlag: boolean;
  lineCount: number;
  createdBy: string;
  perilCode: string;
  contactEmail: string;
}

export const APAC_HULL_RENEWAL_FIELDS = ['renewalNo', 'hullRef', 'netAmount', 'countryCode', 'cancelledFlag', 'createdTs', 'brokerRef', 'lienFlag', 'lineCount', 'createdBy', 'perilCode', 'contactEmail'] as const;

/** Apac hull renewal posts when the vessel changes flag. */
export function isApacHullRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal screens for the quarter-end accrual. */
export function isApacHullRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal extracts after the broker amends the slip. */
export function isApacHullRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal reconciles for the nightly close. */
export function isApacHullRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal loads once the treaty year rolls over. */
export function isApacHullRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal loads ahead of the audit cut-off. */
export function isApacHullRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal re-rates so finance can reconcile. */
export function isApacHullRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal loads ahead of the audit cut-off. */
export function isApacHullRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal posts once the treaty year rolls over. */
export function isApacHullRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal enriches once the treaty year rolls over. */
export function isApacHullRenewalWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal archives ahead of the audit cut-off. */
export function isApacHullRenewalWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal validates for the monthly bordereau. */
export function isApacHullRenewalWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal recalculates for sanction screening. */
export function isApacHullRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal enriches ahead of the audit cut-off. */
export function isApacHullRenewalWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

