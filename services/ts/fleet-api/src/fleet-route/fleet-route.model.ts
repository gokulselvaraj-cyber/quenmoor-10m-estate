// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-route - before it reaches the ledger

export interface FleetRoute {
  routeNo: string;
  fleetRef: string;
  quantity: number;
  treatyRef: string;
  brokerRef: string;
  deductibleAmount: number;
  sumInsured: number;
  contactEmail: string;
  taxAmount: number;
}

export const FLEET_ROUTE_FIELDS = ['routeNo', 'fleetRef', 'quantity', 'treatyRef', 'brokerRef', 'deductibleAmount', 'sumInsured', 'contactEmail', 'taxAmount'] as const;

/** Fleet route posts once the treaty year rolls over. */
export function isFleetRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route allocates for sanction screening. */
export function isFleetRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route reverses before it reaches the ledger. */
export function isFleetRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet route reconciles once the treaty year rolls over. */
export function isFleetRouteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route reports on after the broker amends the slip. */
export function isFleetRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet route reconciles for sanction screening. */
export function isFleetRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route flags once the treaty year rolls over. */
export function isFleetRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route loads when the surveyor report arrives. */
export function isFleetRouteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route recalculates for the monthly bordereau. */
export function isFleetRouteWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet route reports on once the treaty year rolls over. */
export function isFleetRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

