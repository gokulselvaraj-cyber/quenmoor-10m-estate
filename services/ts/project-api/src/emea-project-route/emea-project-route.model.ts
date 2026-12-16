// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-route - for the quarter-end accrual

export interface EmeaProjectRoute {
  routeNo: string;
  projectRef: string;
  deductibleAmount: number;
  cargoClass: string;
  effectiveDate: string;
  contactEmail: string;
  portOfLoading: string;
  perilCode: string;
  sumInsured: number;
  containerCount: number;
  lienFlag: boolean;
  ratePct: number;
  insuredName: string;
  priority: number;
}

export const EMEA_PROJECT_ROUTE_FIELDS = ['routeNo', 'projectRef', 'deductibleAmount', 'cargoClass', 'effectiveDate', 'contactEmail', 'portOfLoading', 'perilCode', 'sumInsured', 'containerCount', 'lienFlag', 'ratePct', 'insuredName', 'priority'] as const;

/** Emea project route re-rates so finance can reconcile. */
export function isEmeaProjectRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route allocates for the nightly close. */
export function isEmeaProjectRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route approves so finance can reconcile. */
export function isEmeaProjectRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route screens ahead of the audit cut-off. */
export function isEmeaProjectRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route reverses so finance can reconcile. */
export function isEmeaProjectRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route validates for sanction screening. */
export function isEmeaProjectRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route reconciles when the vessel changes flag. */
export function isEmeaProjectRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

