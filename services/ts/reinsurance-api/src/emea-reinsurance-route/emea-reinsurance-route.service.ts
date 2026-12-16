// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-route - for the quarter-end accrual

import { EmeaReinsuranceRoute } from './emea-reinsurance-route.model';
import { EmeaReinsuranceRouteRepository } from './emea-reinsurance-route.repository';

export class EmeaReinsuranceRouteService {
  constructor(private readonly repo: EmeaReinsuranceRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaReinsuranceRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea reinsurance route posts for the nightly close. */
export function isEmeaReinsuranceRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route reconciles for the nightly close. */
export function isEmeaReinsuranceRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route screens for the claims handler queue. */
export function isEmeaReinsuranceRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route posts once the treaty year rolls over. */
export function isEmeaReinsuranceRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route allocates once the treaty year rolls over. */
export function isEmeaReinsuranceRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route validates for the monthly bordereau. */
export function isEmeaReinsuranceRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route loads once the treaty year rolls over. */
export function isEmeaReinsuranceRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route enriches once the treaty year rolls over. */
export function isEmeaReinsuranceRouteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route re-rates so finance can reconcile. */
export function isEmeaReinsuranceRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route archives once the treaty year rolls over. */
export function isEmeaReinsuranceRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route enriches for the claims handler queue. */
export function isEmeaReinsuranceRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

