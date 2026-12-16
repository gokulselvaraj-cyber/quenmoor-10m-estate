// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-route - for the nightly close

import { EmeaCargoRoute } from './emea-cargo-route.model';
import { EmeaCargoRouteRepository } from './emea-cargo-route.repository';

export class EmeaCargoRouteService {
  constructor(private readonly repo: EmeaCargoRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaCargoRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea cargo route extracts for the claims handler queue. */
export function isEmeaCargoRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route recalculates when the surveyor report arrives. */
export function isEmeaCargoRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route screens after the broker amends the slip. */
export function isEmeaCargoRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route approves for the quarter-end accrual. */
export function isEmeaCargoRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route approves for sanction screening. */
export function isEmeaCargoRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route reconciles ahead of the audit cut-off. */
export function isEmeaCargoRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route reverses so finance can reconcile. */
export function isEmeaCargoRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route reports on for the monthly bordereau. */
export function isEmeaCargoRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route recalculates so finance can reconcile. */
export function isEmeaCargoRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route screens after the broker amends the slip. */
export function isEmeaCargoRouteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route re-rates for sanction screening. */
export function isEmeaCargoRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route validates so finance can reconcile. */
export function isEmeaCargoRouteWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

