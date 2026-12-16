// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-route - for sanction screening

import { ApacBrokerRoute } from './apac-broker-route.model';
import { ApacBrokerRouteRepository } from './apac-broker-route.repository';

export class ApacBrokerRouteService {
  constructor(private readonly repo: ApacBrokerRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacBrokerRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac broker route validates for the claims handler queue. */
export function isApacBrokerRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route approves ahead of the audit cut-off. */
export function isApacBrokerRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route loads once the treaty year rolls over. */
export function isApacBrokerRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route reverses before it reaches the ledger. */
export function isApacBrokerRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker route reports on once the treaty year rolls over. */
export function isApacBrokerRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route posts after the broker amends the slip. */
export function isApacBrokerRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route allocates for the quarter-end accrual. */
export function isApacBrokerRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker route validates for the nightly close. */
export function isApacBrokerRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker route enriches for the monthly bordereau. */
export function isApacBrokerRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker route recalculates when the surveyor report arrives. */
export function isApacBrokerRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

