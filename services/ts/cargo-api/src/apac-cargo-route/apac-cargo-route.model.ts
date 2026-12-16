// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-route - before it reaches the ledger

export interface ApacCargoRoute {
  routeNo: string;
  cargoRef: string;
  grossAmount: number;
  quantity: number;
  priority: number;
  approvedFlag: boolean;
  sumInsured: number;
  ratePct: number;
  currencyCode: string;
}

export const APAC_CARGO_ROUTE_FIELDS = ['routeNo', 'cargoRef', 'grossAmount', 'quantity', 'priority', 'approvedFlag', 'sumInsured', 'ratePct', 'currencyCode'] as const;

/** Apac cargo route reports on so finance can reconcile. */
export function isApacCargoRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route allocates before it reaches the ledger. */
export function isApacCargoRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo route allocates so finance can reconcile. */
export function isApacCargoRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route recalculates for the claims handler queue. */
export function isApacCargoRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route validates for the monthly bordereau. */
export function isApacCargoRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route re-rates for the monthly bordereau. */
export function isApacCargoRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route allocates for the monthly bordereau. */
export function isApacCargoRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

