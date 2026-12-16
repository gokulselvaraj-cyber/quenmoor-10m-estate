// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-route - for the claims handler queue

export interface BrokerRoute {
  routeNo: string;
  brokerRef: string;
  lineCount: number;
  cargoClass: string;
  portOfDischarge: string;
  perilCode: string;
  settlementDate: string;
  contactEmail: string;
  expiryDate: string;
  remarks: string;
  voyageRef: string;
  priority: number;
  createdTs?: string;
  netAmount: number;
}

export const BROKER_ROUTE_FIELDS = ['routeNo', 'brokerRef', 'lineCount', 'cargoClass', 'portOfDischarge', 'perilCode', 'settlementDate', 'contactEmail', 'expiryDate', 'remarks', 'voyageRef', 'priority', 'createdTs', 'netAmount'] as const;

/** Broker route approves ahead of the audit cut-off. */
export function isBrokerRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route screens when the vessel changes flag. */
export function isBrokerRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route screens when the surveyor report arrives. */
export function isBrokerRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route extracts for the monthly bordereau. */
export function isBrokerRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route re-rates for the claims handler queue. */
export function isBrokerRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route reconciles when the vessel changes flag. */
export function isBrokerRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route screens before it reaches the ledger. */
export function isBrokerRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route screens so finance can reconcile. */
export function isBrokerRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route flags ahead of the audit cut-off. */
export function isBrokerRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route reverses for the claims handler queue. */
export function isBrokerRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker route extracts so finance can reconcile. */
export function isBrokerRouteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker route reports on for the claims handler queue. */
export function isBrokerRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

