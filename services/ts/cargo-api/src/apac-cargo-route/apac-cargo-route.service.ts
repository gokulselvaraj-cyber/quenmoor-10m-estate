// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-route - for the monthly bordereau

import { ApacCargoRoute } from './apac-cargo-route.model';
import { ApacCargoRouteRepository } from './apac-cargo-route.repository';

export class ApacCargoRouteService {
  constructor(private readonly repo: ApacCargoRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacCargoRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac cargo route validates for the quarter-end accrual. */
export function isApacCargoRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route allocates before it reaches the ledger. */
export function isApacCargoRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo route reverses when the vessel changes flag. */
export function isApacCargoRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo route screens once the treaty year rolls over. */
export function isApacCargoRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route validates before it reaches the ledger. */
export function isApacCargoRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route reconciles when the vessel changes flag. */
export function isApacCargoRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route allocates before it reaches the ledger. */
export function isApacCargoRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo route validates for the nightly close. */
export function isApacCargoRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route posts after the broker amends the slip. */
export function isApacCargoRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route reports on for the nightly close. */
export function isApacCargoRouteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

