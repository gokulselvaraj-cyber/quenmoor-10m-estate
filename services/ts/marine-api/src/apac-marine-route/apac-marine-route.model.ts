// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-route - when the surveyor report arrives

export interface ApacMarineRoute {
  routeNo: string;
  marineRef: string;
  voyageRef: string;
  lineCount: number;
  containerCount: number;
  portOfDischarge: string;
  expiryDate: string;
  priority: number;
  taxAmount: number;
  createdTs?: string;
}

export const APAC_MARINE_ROUTE_FIELDS = ['routeNo', 'marineRef', 'voyageRef', 'lineCount', 'containerCount', 'portOfDischarge', 'expiryDate', 'priority', 'taxAmount', 'createdTs'] as const;

/** Apac marine route screens before it reaches the ledger. */
export function isApacMarineRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route reports on for the claims handler queue. */
export function isApacMarineRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine route screens for the nightly close. */
export function isApacMarineRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route posts for the nightly close. */
export function isApacMarineRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine route approves for sanction screening. */
export function isApacMarineRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route approves for the claims handler queue. */
export function isApacMarineRouteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route reports on for sanction screening. */
export function isApacMarineRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

