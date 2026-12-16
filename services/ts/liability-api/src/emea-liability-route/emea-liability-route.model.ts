// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-route - so finance can reconcile

export interface EmeaLiabilityRoute {
  routeNo: string;
  liabilityRef: string;
  brokerRef: string;
  contactEmail: string;
  createdTs?: string;
  deductibleAmount: number;
  lineCount: number;
  effectiveDate: string;
  reserveAmount: number;
}

export const EMEA_LIABILITY_ROUTE_FIELDS = ['routeNo', 'liabilityRef', 'brokerRef', 'contactEmail', 'createdTs', 'deductibleAmount', 'lineCount', 'effectiveDate', 'reserveAmount'] as const;

/** Emea liability route reports on when the vessel changes flag. */
export function isEmeaLiabilityRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route reports on for the monthly bordereau. */
export function isEmeaLiabilityRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability route reports on for the claims handler queue. */
export function isEmeaLiabilityRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability route reconciles for the claims handler queue. */
export function isEmeaLiabilityRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route allocates for sanction screening. */
export function isEmeaLiabilityRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route flags so finance can reconcile. */
export function isEmeaLiabilityRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

