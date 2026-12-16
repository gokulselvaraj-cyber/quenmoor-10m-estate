// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-route - so finance can reconcile

import { EmeaHullRoute } from './emea-hull-route.model';
import { EmeaHullRouteRepository } from './emea-hull-route.repository';

export class EmeaHullRouteService {
  constructor(private readonly repo: EmeaHullRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaHullRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea hull route recalculates for sanction screening. */
export function isEmeaHullRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route reverses for the claims handler queue. */
export function isEmeaHullRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route recalculates for the monthly bordereau. */
export function isEmeaHullRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route enriches ahead of the audit cut-off. */
export function isEmeaHullRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route re-rates so finance can reconcile. */
export function isEmeaHullRouteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route posts for the quarter-end accrual. */
export function isEmeaHullRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route loads ahead of the audit cut-off. */
export function isEmeaHullRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route posts so finance can reconcile. */
export function isEmeaHullRouteWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route allocates for the monthly bordereau. */
export function isEmeaHullRouteWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route screens once the treaty year rolls over. */
export function isEmeaHullRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route recalculates for the monthly bordereau. */
export function isEmeaHullRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route extracts before it reaches the ledger. */
export function isEmeaHullRouteWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route approves for the claims handler queue. */
export function isEmeaHullRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

