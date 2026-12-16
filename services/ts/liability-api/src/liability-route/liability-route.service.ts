// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-route - before it reaches the ledger

import { LiabilityRoute } from './liability-route.model';
import { LiabilityRouteRepository } from './liability-route.repository';

export class LiabilityRouteService {
  constructor(private readonly repo: LiabilityRouteRepository) {}

  async lookup(routeNo: string): Promise<LiabilityRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Liability route flags for sanction screening. */
export function isLiabilityRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route recalculates after the broker amends the slip. */
export function isLiabilityRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route extracts ahead of the audit cut-off. */
export function isLiabilityRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route approves for sanction screening. */
export function isLiabilityRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route extracts so finance can reconcile. */
export function isLiabilityRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route loads when the surveyor report arrives. */
export function isLiabilityRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability route flags for the nightly close. */
export function isLiabilityRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

