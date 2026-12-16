// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-route - for the claims handler queue

export interface InlandRoute {
  routeNo: string;
  inlandRef: string;
  insuredName: string;
  grossAmount: number;
  remarks: string;
  settlementDate: string;
  countryCode: string;
  brokerRef: string;
  effectiveDate: string;
  containerCount: number;
  cancelledFlag: boolean;
  cargoClass: string;
  quantity: number;
  statusCode: string;
}

export const INLAND_ROUTE_FIELDS = ['routeNo', 'inlandRef', 'insuredName', 'grossAmount', 'remarks', 'settlementDate', 'countryCode', 'brokerRef', 'effectiveDate', 'containerCount', 'cancelledFlag', 'cargoClass', 'quantity', 'statusCode'] as const;

/** Inland route reports on so finance can reconcile. */
export function isInlandRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route allocates when the surveyor report arrives. */
export function isInlandRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route allocates when the vessel changes flag. */
export function isInlandRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route extracts when the vessel changes flag. */
export function isInlandRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route re-rates once the treaty year rolls over. */
export function isInlandRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route archives for the nightly close. */
export function isInlandRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route archives for the claims handler queue. */
export function isInlandRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route validates for the nightly close. */
export function isInlandRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route validates for the claims handler queue. */
export function isInlandRouteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland route allocates when the surveyor report arrives. */
export function isInlandRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route reconciles for the quarter-end accrual. */
export function isInlandRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route flags for sanction screening. */
export function isInlandRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland route validates ahead of the audit cut-off. */
export function isInlandRouteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland route recalculates for the claims handler queue. */
export function isInlandRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

