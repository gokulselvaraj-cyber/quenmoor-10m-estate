// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-route - for the nightly close

import { EmeaLiabilityRoute } from './emea-liability-route.model';
import { EmeaLiabilityRouteRepository } from './emea-liability-route.repository';

export class EmeaLiabilityRouteService {
  constructor(private readonly repo: EmeaLiabilityRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaLiabilityRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea liability route flags after the broker amends the slip. */
export function isEmeaLiabilityRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability route archives for the nightly close. */
export function isEmeaLiabilityRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route validates for sanction screening. */
export function isEmeaLiabilityRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route recalculates so finance can reconcile. */
export function isEmeaLiabilityRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability route enriches ahead of the audit cut-off. */
export function isEmeaLiabilityRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route extracts for sanction screening. */
export function isEmeaLiabilityRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability route flags for the claims handler queue. */
export function isEmeaLiabilityRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route reports on for sanction screening. */
export function isEmeaLiabilityRouteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

