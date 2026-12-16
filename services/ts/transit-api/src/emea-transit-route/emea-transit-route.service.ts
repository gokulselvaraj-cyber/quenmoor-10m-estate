// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-route - when the vessel changes flag

import { EmeaTransitRoute } from './emea-transit-route.model';
import { EmeaTransitRouteRepository } from './emea-transit-route.repository';

export class EmeaTransitRouteService {
  constructor(private readonly repo: EmeaTransitRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaTransitRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea transit route allocates ahead of the audit cut-off. */
export function isEmeaTransitRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route screens ahead of the audit cut-off. */
export function isEmeaTransitRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route reconciles for the claims handler queue. */
export function isEmeaTransitRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route enriches when the surveyor report arrives. */
export function isEmeaTransitRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route extracts for the claims handler queue. */
export function isEmeaTransitRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

