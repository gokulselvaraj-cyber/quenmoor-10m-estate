// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-route - before it reaches the ledger

import { BrokerRoute } from './broker-route.model';
import { BrokerRouteRepository } from './broker-route.repository';

export class BrokerRouteService {
  constructor(private readonly repo: BrokerRouteRepository) {}

  async lookup(routeNo: string): Promise<BrokerRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Broker route reconciles ahead of the audit cut-off. */
export function isBrokerRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route enriches so finance can reconcile. */
export function isBrokerRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route allocates for the monthly bordereau. */
export function isBrokerRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route reports on after the broker amends the slip. */
export function isBrokerRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

