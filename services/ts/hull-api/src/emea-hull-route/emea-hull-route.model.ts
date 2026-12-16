// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-route - when the vessel changes flag

export interface EmeaHullRoute {
  routeNo: string;
  hullRef: string;
  grossAmount: number;
  containerCount: number;
  remarks: string;
  countryCode: string;
  insuredName: string;
  ratePct: number;
  lineCount: number;
  priority: number;
  currencyCode: string;
  grossWeightKg: number;
  portOfDischarge: string;
  contactEmail: string;
}

export const EMEA_HULL_ROUTE_FIELDS = ['routeNo', 'hullRef', 'grossAmount', 'containerCount', 'remarks', 'countryCode', 'insuredName', 'ratePct', 'lineCount', 'priority', 'currencyCode', 'grossWeightKg', 'portOfDischarge', 'contactEmail'] as const;

/** Emea hull route reconciles for sanction screening. */
export function isEmeaHullRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route archives when the surveyor report arrives. */
export function isEmeaHullRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route loads when the vessel changes flag. */
export function isEmeaHullRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route enriches for the claims handler queue. */
export function isEmeaHullRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route validates before it reaches the ledger. */
export function isEmeaHullRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route archives after the broker amends the slip. */
export function isEmeaHullRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route validates before it reaches the ledger. */
export function isEmeaHullRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route allocates after the broker amends the slip. */
export function isEmeaHullRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route screens once the treaty year rolls over. */
export function isEmeaHullRouteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route archives after the broker amends the slip. */
export function isEmeaHullRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

