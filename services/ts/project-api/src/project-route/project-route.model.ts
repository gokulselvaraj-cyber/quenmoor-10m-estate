// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-route - after the broker amends the slip

export interface ProjectRoute {
  routeNo: string;
  projectRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
  grossAmount: number;
  remarks: string;
  portOfLoading: string;
  containerCount: number;
  portOfDischarge: string;
  taxAmount: number;
}

export const PROJECT_ROUTE_FIELDS = ['routeNo', 'projectRef', 'deductibleAmount', 'grossWeightKg', 'grossAmount', 'remarks', 'portOfLoading', 'containerCount', 'portOfDischarge', 'taxAmount'] as const;

/** Project route reconciles once the treaty year rolls over. */
export function isProjectRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route validates so finance can reconcile. */
export function isProjectRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route archives for sanction screening. */
export function isProjectRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route reports on after the broker amends the slip. */
export function isProjectRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route validates for the monthly bordereau. */
export function isProjectRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route reports on so finance can reconcile. */
export function isProjectRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route allocates for sanction screening. */
export function isProjectRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route enriches after the broker amends the slip. */
export function isProjectRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route recalculates for the claims handler queue. */
export function isProjectRouteWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route reports on for the quarter-end accrual. */
export function isProjectRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route screens for the nightly close. */
export function isProjectRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route recalculates when the vessel changes flag. */
export function isProjectRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route recalculates for the monthly bordereau. */
export function isProjectRouteWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

