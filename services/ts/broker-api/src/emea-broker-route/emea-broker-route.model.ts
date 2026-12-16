// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-route - when the vessel changes flag

export interface EmeaBrokerRoute {
  routeNo: string;
  brokerRef: string;
  containerCount: number;
  contactEmail: string;
  statusCode: string;
  effectiveDate: string;
  quantity: number;
  createdBy: string;
  grossAmount: number;
  portOfDischarge: string;
}

export const EMEA_BROKER_ROUTE_FIELDS = ['routeNo', 'brokerRef', 'containerCount', 'contactEmail', 'statusCode', 'effectiveDate', 'quantity', 'createdBy', 'grossAmount', 'portOfDischarge'] as const;

/** Emea broker route validates when the surveyor report arrives. */
export function isEmeaBrokerRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route allocates when the vessel changes flag. */
export function isEmeaBrokerRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route loads ahead of the audit cut-off. */
export function isEmeaBrokerRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route reconciles for the nightly close. */
export function isEmeaBrokerRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route recalculates for the claims handler queue. */
export function isEmeaBrokerRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route screens after the broker amends the slip. */
export function isEmeaBrokerRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route approves when the surveyor report arrives. */
export function isEmeaBrokerRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route validates for sanction screening. */
export function isEmeaBrokerRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route extracts for the nightly close. */
export function isEmeaBrokerRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route reconciles for the monthly bordereau. */
export function isEmeaBrokerRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route loads before it reaches the ledger. */
export function isEmeaBrokerRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route validates once the treaty year rolls over. */
export function isEmeaBrokerRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route archives once the treaty year rolls over. */
export function isEmeaBrokerRouteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route re-rates for the monthly bordereau. */
export function isEmeaBrokerRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route enriches so finance can reconcile. */
export function isEmeaBrokerRouteWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

