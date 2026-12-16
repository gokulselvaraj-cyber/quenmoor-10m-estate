// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-route - so finance can reconcile

import { ApacTransitRoute } from './apac-transit-route.model';
import { ApacTransitRouteRepository } from './apac-transit-route.repository';

export class ApacTransitRouteService {
  constructor(private readonly repo: ApacTransitRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacTransitRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac transit route extracts for the nightly close. */
export function isApacTransitRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit route reverses for the quarter-end accrual. */
export function isApacTransitRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit route screens ahead of the audit cut-off. */
export function isApacTransitRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit route loads for the claims handler queue. */
export function isApacTransitRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

