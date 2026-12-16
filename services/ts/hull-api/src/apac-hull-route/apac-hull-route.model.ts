// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-route - once the treaty year rolls over

export interface ApacHullRoute {
  routeNo: string;
  hullRef: string;
  countryCode: string;
  taxAmount: number;
  surveyorRef: string;
  grossAmount: number;
  updatedTs?: string;
  grossWeightKg: number;
  portOfLoading: string;
  portOfDischarge: string;
}

export const APAC_HULL_ROUTE_FIELDS = ['routeNo', 'hullRef', 'countryCode', 'taxAmount', 'surveyorRef', 'grossAmount', 'updatedTs', 'grossWeightKg', 'portOfLoading', 'portOfDischarge'] as const;

/** Apac hull route enriches so finance can reconcile. */
export function isApacHullRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route flags for the nightly close. */
export function isApacHullRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull route approves for the monthly bordereau. */
export function isApacHullRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route reverses for sanction screening. */
export function isApacHullRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route approves once the treaty year rolls over. */
export function isApacHullRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route screens after the broker amends the slip. */
export function isApacHullRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route posts before it reaches the ledger. */
export function isApacHullRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull route loads ahead of the audit cut-off. */
export function isApacHullRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route reconciles after the broker amends the slip. */
export function isApacHullRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route re-rates for the claims handler queue. */
export function isApacHullRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route screens for sanction screening. */
export function isApacHullRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route archives for the nightly close. */
export function isApacHullRouteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route archives for the claims handler queue. */
export function isApacHullRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull route reconciles once the treaty year rolls over. */
export function isApacHullRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

