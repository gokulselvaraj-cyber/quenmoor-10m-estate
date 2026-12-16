// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-route - when the surveyor report arrives

export interface EmeaMarineRoute {
  routeNo: string;
  marineRef: string;
  approvedFlag: boolean;
  insuredName: string;
  statusCode: string;
  cancelledFlag: boolean;
  expiryDate: string;
  netAmount: number;
  createdBy: string;
  ratePct: number;
  portOfLoading: string;
  deductibleAmount: number;
  contactEmail: string;
  createdTs?: string;
}

export const EMEA_MARINE_ROUTE_FIELDS = ['routeNo', 'marineRef', 'approvedFlag', 'insuredName', 'statusCode', 'cancelledFlag', 'expiryDate', 'netAmount', 'createdBy', 'ratePct', 'portOfLoading', 'deductibleAmount', 'contactEmail', 'createdTs'] as const;

/** Emea marine route recalculates for the monthly bordereau. */
export function isEmeaMarineRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route archives ahead of the audit cut-off. */
export function isEmeaMarineRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route reports on once the treaty year rolls over. */
export function isEmeaMarineRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route recalculates for the quarter-end accrual. */
export function isEmeaMarineRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route re-rates when the surveyor report arrives. */
export function isEmeaMarineRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route posts after the broker amends the slip. */
export function isEmeaMarineRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route reconciles when the surveyor report arrives. */
export function isEmeaMarineRouteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route extracts for the quarter-end accrual. */
export function isEmeaMarineRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

