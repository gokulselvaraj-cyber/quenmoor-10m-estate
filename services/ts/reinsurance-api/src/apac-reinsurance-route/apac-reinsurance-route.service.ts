// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-route - so finance can reconcile

import { ApacReinsuranceRoute } from './apac-reinsurance-route.model';
import { ApacReinsuranceRouteRepository } from './apac-reinsurance-route.repository';

export class ApacReinsuranceRouteService {
  constructor(private readonly repo: ApacReinsuranceRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacReinsuranceRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac reinsurance route recalculates for sanction screening. */
export function isApacReinsuranceRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route flags for the monthly bordereau. */
export function isApacReinsuranceRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route archives for the nightly close. */
export function isApacReinsuranceRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route loads for the nightly close. */
export function isApacReinsuranceRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route loads when the vessel changes flag. */
export function isApacReinsuranceRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

