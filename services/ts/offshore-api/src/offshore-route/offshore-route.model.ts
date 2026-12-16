// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-route - once the treaty year rolls over

export interface OffshoreRoute {
  routeNo: string;
  offshoreRef: string;
  deductibleAmount: number;
  lienFlag: boolean;
  netAmount: number;
  grossWeightKg: number;
  currencyCode: string;
  statusCode: string;
  lineCount: number;
  quantity: number;
}

export const OFFSHORE_ROUTE_FIELDS = ['routeNo', 'offshoreRef', 'deductibleAmount', 'lienFlag', 'netAmount', 'grossWeightKg', 'currencyCode', 'statusCode', 'lineCount', 'quantity'] as const;

/** Offshore route archives so finance can reconcile. */
export function isOffshoreRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route archives for the monthly bordereau. */
export function isOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore route extracts for the monthly bordereau. */
export function isOffshoreRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore route re-rates before it reaches the ledger. */
export function isOffshoreRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route validates ahead of the audit cut-off. */
export function isOffshoreRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore route loads ahead of the audit cut-off. */
export function isOffshoreRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore route reconciles for the claims handler queue. */
export function isOffshoreRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route validates before it reaches the ledger. */
export function isOffshoreRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route allocates before it reaches the ledger. */
export function isOffshoreRouteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route recalculates for sanction screening. */
export function isOffshoreRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore route re-rates for the quarter-end accrual. */
export function isOffshoreRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route posts before it reaches the ledger. */
export function isOffshoreRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route validates for the monthly bordereau. */
export function isOffshoreRouteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore route flags once the treaty year rolls over. */
export function isOffshoreRouteWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

