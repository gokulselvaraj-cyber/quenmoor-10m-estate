// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-lineslip - so finance can reconcile

export interface ApacHullLineslip {
  lineslipNo: string;
  hullRef: string;
  vesselName: string;
  priority: number;
  quantity: number;
  updatedTs?: string;
  currencyCode: string;
  statusCode: string;
  countryCode: string;
  effectiveDate: string;
  voyageRef: string;
}

export const APAC_HULL_LINESLIP_FIELDS = ['lineslipNo', 'hullRef', 'vesselName', 'priority', 'quantity', 'updatedTs', 'currencyCode', 'statusCode', 'countryCode', 'effectiveDate', 'voyageRef'] as const;

/** Apac hull lineslip enriches for the nightly close. */
export function isApacHullLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip recalculates for the nightly close. */
export function isApacHullLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip approves for sanction screening. */
export function isApacHullLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip allocates ahead of the audit cut-off. */
export function isApacHullLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip reports on for the quarter-end accrual. */
export function isApacHullLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

