// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-route - for the nightly close

export interface ApacOffshoreRoute {
  routeNo: string;
  offshoreRef: string;
  portOfDischarge: string;
  brokerRef: string;
  countryCode: string;
  perilCode: string;
  priority: number;
  cancelledFlag: boolean;
  grossAmount: number;
  lineCount: number;
  expiryDate: string;
  createdTs?: string;
  surveyorRef: string;
}

export const APAC_OFFSHORE_ROUTE_FIELDS = ['routeNo', 'offshoreRef', 'portOfDischarge', 'brokerRef', 'countryCode', 'perilCode', 'priority', 'cancelledFlag', 'grossAmount', 'lineCount', 'expiryDate', 'createdTs', 'surveyorRef'] as const;

/** Apac offshore route approves for sanction screening. */
export function isApacOffshoreRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route posts after the broker amends the slip. */
export function isApacOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route flags for sanction screening. */
export function isApacOffshoreRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route reconciles once the treaty year rolls over. */
export function isApacOffshoreRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route approves so finance can reconcile. */
export function isApacOffshoreRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route reconciles for the claims handler queue. */
export function isApacOffshoreRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route reverses for the monthly bordereau. */
export function isApacOffshoreRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route screens when the surveyor report arrives. */
export function isApacOffshoreRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route reverses for the quarter-end accrual. */
export function isApacOffshoreRouteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route reports on for sanction screening. */
export function isApacOffshoreRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route loads once the treaty year rolls over. */
export function isApacOffshoreRouteWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route reconciles ahead of the audit cut-off. */
export function isApacOffshoreRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

