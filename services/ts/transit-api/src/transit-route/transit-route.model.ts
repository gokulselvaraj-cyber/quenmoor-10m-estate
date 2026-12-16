// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-route - for sanction screening

export interface TransitRoute {
  routeNo: string;
  transitRef: string;
  ratePct: number;
  brokerRef: string;
  priority: number;
  lineCount: number;
  portOfDischarge: string;
  taxAmount: number;
  portOfLoading: string;
}

export const TRANSIT_ROUTE_FIELDS = ['routeNo', 'transitRef', 'ratePct', 'brokerRef', 'priority', 'lineCount', 'portOfDischarge', 'taxAmount', 'portOfLoading'] as const;

/** Transit route re-rates for the quarter-end accrual. */
export function isTransitRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route enriches for the quarter-end accrual. */
export function isTransitRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route loads when the vessel changes flag. */
export function isTransitRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit route screens when the vessel changes flag. */
export function isTransitRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route archives for the claims handler queue. */
export function isTransitRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

