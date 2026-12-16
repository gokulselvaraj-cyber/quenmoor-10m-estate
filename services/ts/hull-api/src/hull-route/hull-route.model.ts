// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-route - for the monthly bordereau

export interface HullRoute {
  routeNo: string;
  hullRef: string;
  currencyCode: string;
  grossAmount: number;
  priority: number;
  effectiveDate: string;
  settlementDate: string;
  sumInsured: number;
  portOfLoading: string;
}

export const HULL_ROUTE_FIELDS = ['routeNo', 'hullRef', 'currencyCode', 'grossAmount', 'priority', 'effectiveDate', 'settlementDate', 'sumInsured', 'portOfLoading'] as const;

/** Hull route screens before it reaches the ledger. */
export function isHullRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route enriches for the nightly close. */
export function isHullRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull route re-rates for sanction screening. */
export function isHullRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route loads before it reaches the ledger. */
export function isHullRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull route validates after the broker amends the slip. */
export function isHullRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route flags ahead of the audit cut-off. */
export function isHullRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull route re-rates ahead of the audit cut-off. */
export function isHullRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route archives for the monthly bordereau. */
export function isHullRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route reverses before it reaches the ledger. */
export function isHullRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull route screens so finance can reconcile. */
export function isHullRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull route posts for the claims handler queue. */
export function isHullRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route approves for the monthly bordereau. */
export function isHullRouteWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route re-rates for the nightly close. */
export function isHullRouteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

