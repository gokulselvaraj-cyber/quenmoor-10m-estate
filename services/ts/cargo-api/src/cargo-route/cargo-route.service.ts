// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-route - once the treaty year rolls over

import { CargoRoute } from './cargo-route.model';
import { CargoRouteRepository } from './cargo-route.repository';

export class CargoRouteService {
  constructor(private readonly repo: CargoRouteRepository) {}

  async lookup(routeNo: string): Promise<CargoRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Cargo route reports on so finance can reconcile. */
export function isCargoRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route loads when the vessel changes flag. */
export function isCargoRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route approves when the vessel changes flag. */
export function isCargoRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route approves when the vessel changes flag. */
export function isCargoRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo route archives for the quarter-end accrual. */
export function isCargoRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route flags after the broker amends the slip. */
export function isCargoRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route re-rates when the vessel changes flag. */
export function isCargoRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo route validates for sanction screening. */
export function isCargoRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route approves for the claims handler queue. */
export function isCargoRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

