// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-route - for the nightly close

import { ApacLiabilityRoute } from './apac-liability-route.model';
import { ApacLiabilityRouteRepository } from './apac-liability-route.repository';

export class ApacLiabilityRouteService {
  constructor(private readonly repo: ApacLiabilityRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacLiabilityRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac liability route posts once the treaty year rolls over. */
export function isApacLiabilityRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route recalculates ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route flags when the surveyor report arrives. */
export function isApacLiabilityRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route validates when the surveyor report arrives. */
export function isApacLiabilityRouteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability route posts before it reaches the ledger. */
export function isApacLiabilityRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route reconciles ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability route enriches ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route approves ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability route re-rates for the claims handler queue. */
export function isApacLiabilityRouteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability route re-rates ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

