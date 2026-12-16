// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-route - ahead of the audit cut-off

export interface MarineRoute {
  routeNo: string;
  marineRef: string;
  sumInsured: number;
  voyageRef: string;
  settlementDate: string;
  deductibleAmount: number;
  effectiveDate: string;
  netAmount: number;
  cancelledFlag: boolean;
  grossAmount: number;
  createdBy: string;
  perilCode: string;
}

export const MARINE_ROUTE_FIELDS = ['routeNo', 'marineRef', 'sumInsured', 'voyageRef', 'settlementDate', 'deductibleAmount', 'effectiveDate', 'netAmount', 'cancelledFlag', 'grossAmount', 'createdBy', 'perilCode'] as const;

/** Marine route flags ahead of the audit cut-off. */
export function isMarineRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine route re-rates when the vessel changes flag. */
export function isMarineRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine route reconciles ahead of the audit cut-off. */
export function isMarineRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine route reconciles for the quarter-end accrual. */
export function isMarineRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine route reverses so finance can reconcile. */
export function isMarineRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine route reconciles before it reaches the ledger. */
export function isMarineRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine route approves for the quarter-end accrual. */
export function isMarineRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine route recalculates ahead of the audit cut-off. */
export function isMarineRouteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine route loads when the surveyor report arrives. */
export function isMarineRouteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine route approves for the quarter-end accrual. */
export function isMarineRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

