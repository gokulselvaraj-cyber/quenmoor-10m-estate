// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-route - so finance can reconcile

export interface ApacStorageRoute {
  routeNo: string;
  storageRef: string;
  cancelledFlag: boolean;
  containerCount: number;
  vesselName: string;
  createdBy: string;
  currencyCode: string;
  settlementDate: string;
  createdTs?: string;
  netAmount: number;
  countryCode: string;
  deductibleAmount: number;
}

export const APAC_STORAGE_ROUTE_FIELDS = ['routeNo', 'storageRef', 'cancelledFlag', 'containerCount', 'vesselName', 'createdBy', 'currencyCode', 'settlementDate', 'createdTs', 'netAmount', 'countryCode', 'deductibleAmount'] as const;

/** Apac storage route enriches for the nightly close. */
export function isApacStorageRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route reconciles when the surveyor report arrives. */
export function isApacStorageRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage route extracts when the surveyor report arrives. */
export function isApacStorageRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route flags for sanction screening. */
export function isApacStorageRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage route reconciles when the vessel changes flag. */
export function isApacStorageRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

