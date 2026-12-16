// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-route - before it reaches the ledger

import { EmeaInlandRoute } from './emea-inland-route.model';
import { EmeaInlandRouteRepository } from './emea-inland-route.repository';

export class EmeaInlandRouteService {
  constructor(private readonly repo: EmeaInlandRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaInlandRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea inland route approves for the quarter-end accrual. */
export function isEmeaInlandRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route flags for the quarter-end accrual. */
export function isEmeaInlandRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route allocates for the monthly bordereau. */
export function isEmeaInlandRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland route archives when the vessel changes flag. */
export function isEmeaInlandRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route screens once the treaty year rolls over. */
export function isEmeaInlandRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route validates for the monthly bordereau. */
export function isEmeaInlandRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

