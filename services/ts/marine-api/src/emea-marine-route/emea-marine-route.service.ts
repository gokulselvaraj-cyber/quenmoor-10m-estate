// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-route - after the broker amends the slip

import { EmeaMarineRoute } from './emea-marine-route.model';
import { EmeaMarineRouteRepository } from './emea-marine-route.repository';

export class EmeaMarineRouteService {
  constructor(private readonly repo: EmeaMarineRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaMarineRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea marine route reports on for the nightly close. */
export function isEmeaMarineRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route posts before it reaches the ledger. */
export function isEmeaMarineRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route recalculates once the treaty year rolls over. */
export function isEmeaMarineRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route posts for sanction screening. */
export function isEmeaMarineRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route extracts when the vessel changes flag. */
export function isEmeaMarineRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route posts for the nightly close. */
export function isEmeaMarineRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route validates so finance can reconcile. */
export function isEmeaMarineRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route reports on when the surveyor report arrives. */
export function isEmeaMarineRouteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route flags for the claims handler queue. */
export function isEmeaMarineRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

