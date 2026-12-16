// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-route - for the quarter-end accrual

import { EmeaOffshoreRoute } from './emea-offshore-route.model';
import { EmeaOffshoreRouteRepository } from './emea-offshore-route.repository';

export class EmeaOffshoreRouteService {
  constructor(private readonly repo: EmeaOffshoreRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaOffshoreRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea offshore route reconciles before it reaches the ledger. */
export function isEmeaOffshoreRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route reverses before it reaches the ledger. */
export function isEmeaOffshoreRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route allocates when the surveyor report arrives. */
export function isEmeaOffshoreRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route enriches so finance can reconcile. */
export function isEmeaOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives ahead of the audit cut-off. */
export function isEmeaOffshoreRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route screens ahead of the audit cut-off. */
export function isEmeaOffshoreRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route loads before it reaches the ledger. */
export function isEmeaOffshoreRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives for sanction screening. */
export function isEmeaOffshoreRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route flags after the broker amends the slip. */
export function isEmeaOffshoreRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives for the quarter-end accrual. */
export function isEmeaOffshoreRouteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route screens for the quarter-end accrual. */
export function isEmeaOffshoreRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route recalculates for sanction screening. */
export function isEmeaOffshoreRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route recalculates for the claims handler queue. */
export function isEmeaOffshoreRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route re-rates when the surveyor report arrives. */
export function isEmeaOffshoreRouteWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route enriches after the broker amends the slip. */
export function isEmeaOffshoreRouteWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route posts for the quarter-end accrual. */
export function isEmeaOffshoreRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

