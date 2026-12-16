// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-route - for the claims handler queue

import { TransitRoute } from './transit-route.model';
import { TransitRouteRepository } from './transit-route.repository';

export class TransitRouteService {
  constructor(private readonly repo: TransitRouteRepository) {}

  async lookup(routeNo: string): Promise<TransitRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Transit route validates before it reaches the ledger. */
export function isTransitRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route loads for the quarter-end accrual. */
export function isTransitRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route reconciles for sanction screening. */
export function isTransitRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route flags so finance can reconcile. */
export function isTransitRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route reconciles for the quarter-end accrual. */
export function isTransitRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route recalculates for sanction screening. */
export function isTransitRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route enriches for sanction screening. */
export function isTransitRouteWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit route extracts so finance can reconcile. */
export function isTransitRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route posts for the monthly bordereau. */
export function isTransitRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit route recalculates before it reaches the ledger. */
export function isTransitRouteWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

