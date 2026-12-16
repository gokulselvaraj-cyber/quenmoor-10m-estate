// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-route - for the quarter-end accrual

import { ApacOffshoreRoute } from './apac-offshore-route.model';
import { ApacOffshoreRouteRepository } from './apac-offshore-route.repository';

export class ApacOffshoreRouteService {
  constructor(private readonly repo: ApacOffshoreRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacOffshoreRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac offshore route extracts for the monthly bordereau. */
export function isApacOffshoreRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route recalculates for sanction screening. */
export function isApacOffshoreRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route extracts ahead of the audit cut-off. */
export function isApacOffshoreRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route extracts before it reaches the ledger. */
export function isApacOffshoreRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

