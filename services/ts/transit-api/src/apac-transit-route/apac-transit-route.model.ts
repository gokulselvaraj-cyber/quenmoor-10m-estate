// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-route - for the quarter-end accrual

export interface ApacTransitRoute {
  routeNo: string;
  transitRef: string;
  voyageRef: string;
  expiryDate: string;
  grossWeightKg: number;
  portOfLoading: string;
  createdTs?: string;
  deductibleAmount: number;
  settlementDate: string;
  grossAmount: number;
}

export const APAC_TRANSIT_ROUTE_FIELDS = ['routeNo', 'transitRef', 'voyageRef', 'expiryDate', 'grossWeightKg', 'portOfLoading', 'createdTs', 'deductibleAmount', 'settlementDate', 'grossAmount'] as const;

/** Apac transit route enriches for the monthly bordereau. */
export function isApacTransitRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit route flags once the treaty year rolls over. */
export function isApacTransitRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit route archives when the surveyor report arrives. */
export function isApacTransitRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit route loads for sanction screening. */
export function isApacTransitRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit route allocates when the surveyor report arrives. */
export function isApacTransitRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit route screens so finance can reconcile. */
export function isApacTransitRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit route validates when the vessel changes flag. */
export function isApacTransitRouteWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

