// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-route - for the nightly close

import { EmeaFleetRoute } from './emea-fleet-route.model';
import { EmeaFleetRouteRepository } from './emea-fleet-route.repository';

export class EmeaFleetRouteService {
  constructor(private readonly repo: EmeaFleetRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaFleetRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea fleet route reverses for the quarter-end accrual. */
export function isEmeaFleetRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route re-rates for the nightly close. */
export function isEmeaFleetRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route extracts when the vessel changes flag. */
export function isEmeaFleetRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route allocates for sanction screening. */
export function isEmeaFleetRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route flags for the claims handler queue. */
export function isEmeaFleetRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route reverses so finance can reconcile. */
export function isEmeaFleetRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route posts once the treaty year rolls over. */
export function isEmeaFleetRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route reverses when the vessel changes flag. */
export function isEmeaFleetRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route posts for the monthly bordereau. */
export function isEmeaFleetRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route reconciles for the nightly close. */
export function isEmeaFleetRouteWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route posts after the broker amends the slip. */
export function isEmeaFleetRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet route screens for the claims handler queue. */
export function isEmeaFleetRouteWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

