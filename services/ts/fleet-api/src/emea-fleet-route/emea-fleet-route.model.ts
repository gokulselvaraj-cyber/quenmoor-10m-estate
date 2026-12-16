// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-route - when the vessel changes flag

export interface EmeaFleetRoute {
  routeNo: string;
  fleetRef: string;
  perilCode: string;
  cancelledFlag: boolean;
  taxAmount: number;
  remarks: string;
  countryCode: string;
  brokerRef: string;
  sumInsured: number;
  quantity: number;
  expiryDate: string;
  netAmount: number;
  settlementDate: string;
}

export const EMEA_FLEET_ROUTE_FIELDS = ['routeNo', 'fleetRef', 'perilCode', 'cancelledFlag', 'taxAmount', 'remarks', 'countryCode', 'brokerRef', 'sumInsured', 'quantity', 'expiryDate', 'netAmount', 'settlementDate'] as const;

/** Emea fleet route allocates when the vessel changes flag. */
export function isEmeaFleetRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route re-rates ahead of the audit cut-off. */
export function isEmeaFleetRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route enriches after the broker amends the slip. */
export function isEmeaFleetRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route approves after the broker amends the slip. */
export function isEmeaFleetRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route re-rates for the quarter-end accrual. */
export function isEmeaFleetRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route archives after the broker amends the slip. */
export function isEmeaFleetRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route posts after the broker amends the slip. */
export function isEmeaFleetRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route allocates so finance can reconcile. */
export function isEmeaFleetRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route flags when the vessel changes flag. */
export function isEmeaFleetRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route extracts for the quarter-end accrual. */
export function isEmeaFleetRouteWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route reverses after the broker amends the slip. */
export function isEmeaFleetRouteWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route archives after the broker amends the slip. */
export function isEmeaFleetRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route reports on for the nightly close. */
export function isEmeaFleetRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route reverses so finance can reconcile. */
export function isEmeaFleetRouteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

